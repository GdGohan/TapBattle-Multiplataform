package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Color;
import android.graphics.drawable.GradientDrawable;
import android.view.Gravity;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStreamReader;
import java.util.ArrayList;
import java.util.Locale;

/**
 * Carregador de mods. Um mod e uma pasta em {@code Mods/<nome>/}. Os dados ficam em {@code Mods/<nome>/assets/}, com o mesmo
 * formato da pasta de dados do jogo (Config/, Dump/, *.pac, Back/, Music/...); os arquivos de identificacao ficam na raiz do mod.
 * Sem a subpasta assets/, a propria pasta do mod e a pasta de dados (formato antigo, como o TFTB). Opcionais na raiz do mod:
 * <ul>
 *   <li>{@code mod.ini}: {@code Name=}, {@code Author=}, {@code Description=}, {@code Icon=} (caminho do icone dentro do mod);</li>
 *   <li>{@code mod_icon.png} (ou {@code MODICON.PNG}, {@code Config/PSP/MODICON.PNG}): icone mostrado na lista.
 *       Sem icone vale o padrao {@code Config/ModLoader/mod_icon.png}.</li>
 * </ul>
 * A tela aparece uma vez, antes do jogo carregar, e so se existir pelo menos um mod (sem a pasta Mods nada muda).
 * Com um mod escolhido, {@link AndroidData#getFile} aponta para a pasta dele: arquivos que o mod nao tem vem do jogo base,
 * menos {@code Config/} (o mod tem as proprias opcoes e saves, criados do zero se faltarem).
 * O mesmo codigo roda no APK e nos ports em C (traduzido); os ports em C esperam {@link #chosen} no laco de boot.
 */
public final class ModLoader {
    private ModLoader() {}

    /** Pasta do mod ativo; null = jogo base. */
    public static volatile File dir;
    /** Nome da pasta do mod ativo; "" = jogo base. */
    public static volatile String active = "";
    /** true quando o jogador escolheu (ou nao havia o que escolher). */
    public static volatile boolean chosen;

    static final String CHOICE_FILE = "Config/ModLoader.sav";
    static final String DEFAULT_ICON = "Config/ModLoader/mod_icon.png";
    static final String BACKGROUND = "Config/ModLoader/bg.jpg";

    static final class ModEntry {
        String id;       // nome da pasta ("" = jogo base)
        String name;
        String author = "";
        String desc = "";
        File dir;        // null = jogo base
        File icon;
    }

    static ArrayList<ModEntry> mods = new ArrayList<ModEntry>();

    // ------------------------------------------------------------------ redirecionamento de arquivos

    /** Chamado por {@link AndroidData#getFile}: devolve o arquivo do mod ativo, ou o do jogo base. */
    static File redirect(String filename, File base) {
        File d = dir;
        if (d == null || filename == null) return base;
        String n = filename.replace("\\", "/");
        while (n.startsWith("/")) n = n.substring(1);
        if (n.equals("Mods") || n.startsWith("Mods/")) return base;
        if (n.length() == 0) return new File(d.getPath());   // copia: os chamadores (ports em C) liberam o File que recebem, e "dir" e estatico
        File m = new File(d, n);
        if (m.exists()) return m;
        // Um mod pode ter assets/ e Dump/ como pastas irmas. Nesse caso dataDir()
        // escolhe a raiz do mod para o Compiler, mas os PACs continuam em assets/.
        File a = new File(d, "assets");
        if (a.isDirectory()) {
            File assetFile = new File(a, n);
            if (assetFile.exists()) return assetFile;
        }
        // Config do mod sobrescreve por arquivo; sem override, preserva a config
        // persistente da base (incluindo Dump.sav) em vez de criar Dump=false no mod.
        if (n.equals("Config") || n.startsWith("Config/")) return base.exists() ? base : m;
        if (!base.exists()) return m;
        return base;
    }

    // ------------------------------------------------------------------ lista de mods

    /** Procura os mods em Mods/. Devolve a quantidade (sem contar o jogo base). */
    public static int scan(Context ctx) {
        ArrayList<ModEntry> list = new ArrayList<ModEntry>();
        ModEntry baseMod = new ModEntry();
        baseMod.id = "";
        baseMod.name = tr("Jogo base", "Base game");
        baseMod.desc = tr("Sem mod: os arquivos do jogo", "No mod: the game's own files");
        baseMod.icon = AndroidData.getBaseFile(ctx, DEFAULT_ICON);
        list.add(baseMod);
        int count = 0;
        try {
            File[] kids = AndroidData.getBaseFile(ctx, "Mods").listFiles();
            if (kids != null) {
                java.util.Arrays.sort(kids, new java.util.Comparator<File>() {
                    public int compare(File a, File b) {
                        return a.getName().compareToIgnoreCase(b.getName());
                    }
                });
                for (File k : kids) {
                    if (!k.isDirectory() || k.getName().startsWith(".")) continue;
                    list.add(readMod(ctx, k));
                    count++;
                }
            }
        } catch (Throwable t) {
            LogUtil.log("ModLoader.scan: " + t);
        }
        mods = list;
        return count;
    }

    /** Usa a raiz quando Dump/ está ao lado de assets/; os demais arquivos recorrem a assets/. */
    static File dataDir(File folder) {
        File a = new File(folder, "assets");
        if (a.isDirectory() && new File(folder, "Dump").isDirectory()) return folder;
        return a.isDirectory() ? a : folder;
    }

    static ModEntry readMod(Context ctx, File folder) {
        ModEntry m = new ModEntry();
        m.id = folder.getName();
        m.name = folder.getName();
        m.dir = folder;
        String iconName = null;
        try {
            File ini = new File(folder, "mod.ini");
            if (ini.isFile()) {
                BufferedReader br = new BufferedReader(new InputStreamReader(new FileInputStream(ini), "UTF-8"));
                try {
                    String line;
                    while ((line = br.readLine()) != null) {
                        line = line.trim();
                        int eq = line.indexOf('=');
                        if (eq < 0 || line.startsWith("//") || line.startsWith("#")) continue;
                        String k = line.substring(0, eq).trim();
                        String v = line.substring(eq + 1).trim();
                        if (k.equalsIgnoreCase("Name") && v.length() > 0) m.name = v;
                        else if (k.equalsIgnoreCase("Author")) m.author = v;
                        else if (k.equalsIgnoreCase("Description")) m.desc = v;
                        else if (k.equalsIgnoreCase("Icon")) iconName = v;
                    }
                } finally {
                    br.close();
                }
            }
        } catch (Throwable t) {
            LogUtil.log("ModLoader mod.ini " + folder + ": " + t);
        }
        String[] tries = {iconName, "mod_icon.png", "MODICON.PNG", "Config/PSP/MODICON.PNG", "icon.png"};
        for (String t : tries) {
            if (t == null || t.length() == 0) continue;
            File f = new File(folder, t);
            if (!f.isFile()) f = new File(dataDir(folder), t);
            if (f.isFile()) {
                m.icon = f;
                break;
            }
        }
        if (m.icon == null) m.icon = AndroidData.getBaseFile(ctx, DEFAULT_ICON);
        return m;
    }

    // ------------------------------------------------------------------ escolha salva

    static String savedChoice(Context ctx) {
        try {
            File f = AndroidData.getBaseFile(ctx, CHOICE_FILE);
            if (!f.isFile()) return "";
            BufferedReader br = new BufferedReader(new InputStreamReader(new FileInputStream(f), "UTF-8"));
            try {
                String l = br.readLine();
                return l == null ? "" : l.trim();
            } finally {
                br.close();
            }
        } catch (Throwable t) {
            return "";
        }
    }

    static void saveChoice(Context ctx, String id) {
        try {
            File f = AndroidData.getBaseFile(ctx, CHOICE_FILE);
            if (f.getParentFile() != null) f.getParentFile().mkdirs();
            FileOutputStream o = new FileOutputStream(f);
            try {
                o.write(id.getBytes("UTF-8"));
            } finally {
                o.close();
            }
        } catch (Throwable t) {
            LogUtil.log("ModLoader.saveChoice: " + t);
        }
    }

    /** Ativa um mod (id = nome da pasta; "" = jogo base). */
    public static void activate(Context ctx, String id) {
        File d = null;
        String act = "";
        if (id != null && id.length() > 0) {
            File f = new File(AndroidData.getBaseFile(ctx, "Mods"), id);
            if (f.isDirectory()) {
                d = dataDir(f);
                act = id;
            }
        }
        active = act;
        dir = d;
        if (d != null) {
            d.mkdirs();
            new File(d, "Config").mkdirs();
        }
        LogUtil.log("ModLoader: " + (d == null ? "jogo base" : "mod " + act));
        if (d != null) {
            // diagnostico: o que o mod traz na pasta de dados (o resto vem do jogo base)
            String[] need = {"gamedata.pac", "text00.pac", "mk.bin", "save.bin", "char00.pac", "back00.pac"};
            String sb = "ModLoader dados em " + d.getAbsolutePath() + ":";
            for (int i = 0; i < need.length; i++) {
                File nf = new File(d, need[i]);
                File bf = AndroidData.getBaseFile(ctx, need[i]);
                sb = sb + " " + need[i] + "=" + (nf.isFile() ? "mod" : (bf.isFile() ? "base" : "AUSENTE"));
            }
            LogUtil.log(sb.toString());
        }
    }

    // ------------------------------------------------------------------ tela

    /**
     * Mostra a tela de mods se houver algum; {@code then} roda depois da escolha (na thread da interface).
     * Sem mods ativa o jogo base e chama {@code then} direto. Aplica {@link #chosen} em qualquer caso.
     */
    public static void show(final Context ctx, final Runnable then) {
        chosen = false;
        int n = 0;
        try {
            n = scan(ctx);
        } catch (Throwable t) {
            LogUtil.log("ModLoader.show: " + t);
        }
        if (n == 0) {
            activate(ctx, "");
            finish(then);
            return;
        }
        String last = savedChoice(ctx);
        dir = null;                          // a tela (fundo, icones) sempre vem do jogo base
        buildPage(ctx, last, then);
    }

    static void finish(Runnable then) {
        chosen = true;
        if (then != null) then.run();
    }

    static void pick(Context ctx, ModEntry m, Runnable then) {
        saveChoice(ctx, m.id);
        activate(ctx, m.id);
        ExtraModes.closeDialog();
        finish(then);
    }

    static void buildPage(final Context ctx, final String last, final Runnable then) {
        FrameLayout root = new FrameLayout(ctx);
        GradientDrawable bgGrad = new GradientDrawable(GradientDrawable.Orientation.TOP_BOTTOM, new int[]{0xFF06182B, 0xFF020812});
        root.setBackground(bgGrad);
        Bitmap bg = loadBitmap(ctx, AndroidData.getBaseFile(ctx, BACKGROUND), 0);
        if (bg != null) {
            ImageView iv = new ImageView(ctx);
            iv.setScaleType(ImageView.ScaleType.CENTER_CROP);
            iv.setImageBitmap(bg);
            root.addView(iv, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
            View shade = new View(ctx);
            shade.setBackgroundColor(0x99000000);        // o fundo do PSP e claro: escurece para a lista ler bem
            root.addView(shade, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        }
        LinearLayout col = new LinearLayout(ctx);
        col.setOrientation(LinearLayout.VERTICAL);
        col.setPadding(ExtraModes.dp(ctx, 20), ExtraModes.dp(ctx, 14), ExtraModes.dp(ctx, 20), ExtraModes.dp(ctx, 14));
        TextView title = ExtraModes.label(ctx, tr("Escolha o mod", "Choose a mod"), 22, 0xFFFFD34D, true);
        col.addView(title, new LinearLayout.LayoutParams(pageWidth(ctx), ViewGroup.LayoutParams.WRAP_CONTENT));
        for (int i = 0; i < mods.size(); i++) {
            final ModEntry m = mods.get(i);
            col.addView(row(ctx, m, m.id.equals(last), new Runnable() {
                public void run() {
                    pick(ctx, m, then);
                }
            }), rowParams(ctx));
        }
        ScrollView sv = new ScrollView(ctx);
        sv.addView(col, new ScrollView.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT));
        root.addView(sv, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        ExtraModes.backAction = null;
        ExtraModes.closeDialog();
        ExtraModes.setContent(ctx, root);
    }

    static int pageWidth(Context ctx) {
        return ctx.getResources().getDisplayMetrics().widthPixels - ExtraModes.dp(ctx, 40);
    }

    static LinearLayout.LayoutParams rowParams(Context ctx) {
        LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(pageWidth(ctx), ViewGroup.LayoutParams.WRAP_CONTENT);
        p.topMargin = ExtraModes.dp(ctx, 10);
        return p;
    }

    static View row(Context ctx, ModEntry m, boolean current, final Runnable action) {
        LinearLayout r = new LinearLayout(ctx);
        r.setOrientation(LinearLayout.HORIZONTAL);
        r.setGravity(Gravity.CENTER_VERTICAL);
        GradientDrawable g = new GradientDrawable();
        g.setColor(0xCC0B2A4A);
        g.setStroke(ExtraModes.dp(ctx, current ? 3 : 2), current ? 0xFFFFD34D : 0xFF39C6FF);
        g.setCornerRadius(ExtraModes.dp(ctx, 10));
        r.setBackground(g);
        r.setPadding(ExtraModes.dp(ctx, 10), ExtraModes.dp(ctx, 8), ExtraModes.dp(ctx, 10), ExtraModes.dp(ctx, 8));
        ImageView icon = new ImageView(ctx);
        icon.setScaleType(ImageView.ScaleType.FIT_CENTER);
        Bitmap b = loadBitmap(ctx, m.icon, ExtraModes.dp(ctx, 64));
        if (b != null) icon.setImageBitmap(b);
        r.addView(icon, new LinearLayout.LayoutParams(ExtraModes.dp(ctx, 64), ExtraModes.dp(ctx, 64)));
        LinearLayout text = new LinearLayout(ctx);
        text.setOrientation(LinearLayout.VERTICAL);
        text.setPadding(ExtraModes.dp(ctx, 12), 0, 0, 0);
        TextView name = ExtraModes.label(ctx, m.name, 18, Color.WHITE, true);
        name.setGravity(Gravity.LEFT);
        text.addView(name);
        String sub = m.author.length() > 0 ? tr("por ", "by ") + m.author : "";
        if (sub.length() > 0) {
            TextView a = ExtraModes.label(ctx, sub, 13, 0xFF9FD8FF, false);
            a.setGravity(Gravity.LEFT);
            text.addView(a);
        }
        if (m.desc.length() > 0) {
            TextView d = ExtraModes.label(ctx, m.desc, 13, 0xFFDDDDDD, false);
            d.setGravity(Gravity.LEFT);
            text.addView(d);
        }
        r.addView(text, new LinearLayout.LayoutParams(pageWidth(ctx) - ExtraModes.dp(ctx, 64 + 20 + 12), ViewGroup.LayoutParams.WRAP_CONTENT));
        r.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                action.run();
            }
        });
        return r;
    }

    /** Decodifica um PNG/JPG qualquer, reduzido para caber em maxPx (0 = tamanho da tela). */
    static Bitmap loadBitmap(Context ctx, File f, int maxPx) {
        try {
            if (f == null || !f.isFile()) return null;
            android.util.DisplayMetrics dm = ctx.getResources().getDisplayMetrics();
            int wantW = maxPx > 0 ? maxPx : dm.widthPixels;
            int wantH = maxPx > 0 ? maxPx : dm.heightPixels;
            BitmapFactory.Options o = new BitmapFactory.Options();
            o.inJustDecodeBounds = true;
            BitmapFactory.decodeFile(f.getAbsolutePath(), o);
            int sample = 1;
            while (o.outWidth / (sample * 2) >= wantW && o.outHeight / (sample * 2) >= wantH) sample *= 2;
            o = new BitmapFactory.Options();
            o.inSampleSize = sample;
            return BitmapFactory.decodeFile(f.getAbsolutePath(), o);
        } catch (Throwable t) {
            return null;
        }
    }

    static String tr(String pt, String en) {
        return Locale.getDefault().getLanguage().equals("pt") ? pt : en;
    }
}
