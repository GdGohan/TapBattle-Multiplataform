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
import java.io.BufferedWriter;
import java.io.FileReader;
import java.io.OutputStreamWriter;
import java.util.LinkedHashSet;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Locale;
import java.util.HashSet;
import java.util.Set;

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
    /** Mods complementares ativos; nunca alteram o mod principal. */
    public static volatile ArrayList<File> multipleDirs = new ArrayList<File>();
    static final Set<String> selectedMultiple = new HashSet<String>();

    /** Prefixo do id de um mod comprado na loja (nao colide com nome de pasta em Mods/). */
    static final String STORE_MOD_PREFIX = "store:";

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
        boolean multiple;
        boolean checked;
    }

    static ArrayList<ModEntry> mods = new ArrayList<ModEntry>();

    // ------------------------------------------------------------------ redirecionamento de arquivos

    /** Chamado por {@link AndroidData#getFile}: devolve o arquivo do mod ativo, ou o do jogo base. */
    static File redirect(String filename, File base) {
        return resolve(filename, base, true);
    }

    /**
     * Igual a {@link #redirect}, mas ignora os mods Multiple/Loja: devolve só o mod principal (ou o jogo base).
     * É o destino de qualquer ESCRITA automática (arquivos padrão, pastas): um mod Multiple é só fonte de leitura
     * e nunca pode receber arquivos que ele não trouxe.
     */
    static File redirectOwn(String filename, File base) {
        return resolve(filename, base, false);
    }

    private static File resolve(String filename, File base, boolean withExtras) {
        if (filename == null) return base;
        String n = filename.replace("\\", "/");
        while (n.startsWith("/")) n = n.substring(1);
        if (n.equals("Mods") || n.startsWith("Mods/")) return base;
        if (n.length() == 0) return dir == null ? base : new File(dir.getPath());
        File primary = resolveIn(dir, n);

        // StoryMode.ini tem leitor próprio (openStory), como o AudioSND.dac: nunca é mesclado nem substituído por um extra.
        if (n.equalsIgnoreCase("Config/StoryMode.ini")) return primary != null && primary.exists() ? primary : base;

        // Configurações textuais são agregadas: principal (ou base) + complementares.
        // AudioSND.dac mantém seu leitor próprio, que também resolve GROUP por pasta.
        if (withExtras && isMergeableConfig(n)) {
            File merged = cachedMergedConfig(n, base);
            if (merged != null) return merged;
        }
        // Complementares (Multiple/Loja, ex.: mod "fix") vencem o mod principal e o jogo base.
        // Exceção: saves (.sav) continuam sendo do mod ativo, para um extra não sequestrar opções/progresso.
        boolean isSave = n.toLowerCase(Locale.ROOT).endsWith(".sav");
        ArrayList<File> extras = withExtras ? multipleDirs : new ArrayList<File>();
        if (!isSave) {
            File f = findInExtras(extras, n);
            if (f != null) return f;
        }
        if (primary != null && primary.exists()) return primary;
        if (isSave) {
            File f = findInExtras(extras, n);
            if (f != null) return f;
        }
        return base;
    }

    // ------------------------------------------------------------------ cache dos complementares
    // Sem cache, cada getFile fazia ate 2 consultas em disco POR mod ativo (e, nos configs mesclados, ainda relia o
    // .stamp), varias vezes por quadro: o jogo ficava mais lento a cada mod marcado.

    /** Extras nunca recebem escrita do jogo: o que cada um tem so e reconferido depois deste tempo. */
    private static final long EXTRA_CACHE_MS = 3000L;
    private static final Object NOT_FOUND = new Object();
    private static final HashMap<String, Object> extraHits = new HashMap<String, Object>();
    private static ArrayList<File> extraHitsOwner;
    private static long extraHitsTime;

    private static synchronized File findInExtras(ArrayList<File> extras, String n) {
        if (extras.isEmpty()) return null;
        long now = System.currentTimeMillis();
        // activate()/applyOwned trocam a lista inteira: lista nova = cache novo
        if (extras != extraHitsOwner || now - extraHitsTime >= EXTRA_CACHE_MS || now < extraHitsTime) {
            extraHits.clear();
            extraHitsOwner = extras;
            extraHitsTime = now;
        }
        Object hit = extraHits.get(n);
        if (hit == null) {
            hit = NOT_FOUND;
            for (int i = 0; i < extras.size(); i++) {
                File f = resolveIn(extras.get(i), n);
                if (f != null && f.exists()) {
                    hit = f;
                    break;
                }
            }
            extraHits.put(n, hit);
        }
        return hit == NOT_FOUND ? null : (File) hit;
    }

    private static final class Merged {
        ArrayList<File> extras;
        String mainStamp;
        File output;       // null = nada a mesclar
        long time;
    }

    private static final HashMap<String, Merged> mergedCache = new HashMap<String, Merged>();

    /** mergedConfig so e refeito se o arquivo principal/base mudar, a lista de mods mudar ou o prazo vencer. */
    private static synchronized File cachedMergedConfig(String relative, File baseFile) {
        ArrayList<File> extras = multipleDirs;
        if (extras.isEmpty()) return null;
        File main = resolveIn(dir, relative);
        if (main == null || !main.isFile()) main = baseFile;
        String stamp = main.getPath() + '|' + main.length() + '|' + main.lastModified();
        long now = System.currentTimeMillis();
        Merged m = mergedCache.get(relative);
        if (m != null && m.extras == extras && m.mainStamp.equals(stamp)
                && now >= m.time && now - m.time < EXTRA_CACHE_MS) return m.output;
        m = new Merged();
        m.extras = extras;
        m.mainStamp = stamp;
        m.output = mergedConfig(relative, baseFile);
        m.time = now;
        mergedCache.put(relative, m);
        return m.output;
    }

    /** Todas as pastas {@code relative} existentes, na ordem de prioridade: pacotes extras (Multiple/Loja), mod ativo, jogo base. Sem repetir. */
    static ArrayList<File> allDirs(Context ctx, String relative) {
        ArrayList<File> out = new ArrayList<File>();
        for (File root : multipleDirs) {
            File f = resolveIn(root, relative);
            if (f != null && f.isDirectory() && !out.contains(f)) out.add(f);
        }
        File p = resolveIn(dir, relative);
        if (p != null && p.isDirectory() && !out.contains(p)) out.add(p);
        File b = AndroidData.getBaseFile(ctx, relative);
        if (b != null && b.isDirectory() && !out.contains(b)) out.add(b);
        return out;
    }

    /**
     * Arquivos textuais de Config podem receber entradas adicionais de mods Multiple.
     * Arquivos de estado (.sav), binários e o AudioSND.dac não passam por esta rotina.
     */
    private static boolean isMergeableConfig(String relative) {
        if (relative == null || !relative.startsWith("Config/") || relative.equals("Config/")) return false;
        String lower = relative.toLowerCase(Locale.ROOT);
        if (lower.endsWith(".sav") || lower.endsWith(".dat") || lower.endsWith(".bin") || lower.endsWith(".png")
                || lower.endsWith(".jpg") || lower.endsWith(".jpeg") || lower.endsWith(".ogg")
                || lower.endsWith(".mp3") || lower.endsWith(".mp4") || lower.endsWith(".webm")
                || lower.endsWith(".dac") && lower.endsWith("audiosnd.dac")) return false;
        return lower.endsWith(".dac") || lower.endsWith(".ini") || lower.endsWith(".cfg")
                || lower.endsWith(".txt") || lower.endsWith(".xml") || lower.endsWith(".json");
    }

    /** Cria uma visão agregada sem modificar os arquivos originais dos mods. */
    private static File mergedConfig(String relative, File baseFile) {
        ArrayList<File> sources = new ArrayList<File>();
        File primary = resolveIn(dir, relative);
        if (primary != null && primary.isFile()) addExisting(sources, primary);
        else addExisting(sources, baseFile);
        for (File root : multipleDirs) addExisting(sources, resolveIn(root, relative));
        if (sources.size() < 2) return null;

        try {
            File baseRoot = baseFile.getParentFile() == null ? baseFile : baseFile.getParentFile().getParentFile();
            if (baseRoot == null) return null;
            File cacheDir = new File(baseRoot, "Config/.modloader_merged");
            if (!cacheDir.isDirectory() && !cacheDir.mkdirs()) return null;
            String safe = relative.substring("Config/".length()).replace('\\', '_').replace('/', '_');
            String cacheName = safe + "_" + Integer.toHexString(relative.hashCode());
            File output = new File(cacheDir, cacheName + ".merged");
            File stamp = new File(cacheDir, cacheName + ".stamp");
            StringBuilder signature = new StringBuilder();
            for (File source : sources) signature.append(source.getAbsolutePath()).append('|')
                    .append(source.length()).append('|').append(source.lastModified()).append(';');
            String sig = signature.toString();
            if (output.isFile() && stamp.isFile()) {
                BufferedReader r = new BufferedReader(new FileReader(stamp));
                String old;
                try { old = r.readLine(); } finally { r.close(); }
                if (sig.equals(old)) return output;
            }

            // Deduplica linhas idênticas, mas conserva blocos e a ordem declarada em cada arquivo.
            LinkedHashSet<String> lines = new LinkedHashSet<String>();
            for (File source : sources) {
                BufferedReader reader = new BufferedReader(new InputStreamReader(new FileInputStream(source), "UTF-8"));
                try {
                    String line;
                    while ((line = reader.readLine()) != null) lines.add(line);
                } finally { reader.close(); }
            }
            BufferedWriter writer = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(output), "UTF-8"));
            try {
                for (String line : lines) { writer.write(line); writer.newLine(); }
            } finally { writer.close(); }
            BufferedWriter sw = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(stamp), "UTF-8"));
            try { sw.write(sig); } finally { sw.close(); }
            return output;
        } catch (Throwable t) {
            LogUtil.log("ModLoader.mergeConfig " + relative + ": " + t);
            return null;
        }
    }

    private static File resolveIn(File root, String relative) {
        if (root == null) return null;
        File direct = new File(root, relative);
        if (direct.exists()) return direct;
        File assets = new File(root, "assets");
        File nested = new File(assets, relative);
        return nested.exists() ? nested : direct;
    }

    /** Arquivos AudioSND.dac em ordem de prioridade: principal, complementares e base. */
    static ArrayList<File> audioConfigFiles(Context ctx) {
        ArrayList<File> out = new ArrayList<File>();
        File primary = resolveIn(dir, "Config/AudioSND.dac");
        boolean hasPrimary = primary != null && primary.isFile();
        addExisting(out, primary);
        for (File root : multipleDirs) addExisting(out, resolveIn(root, "Config/AudioSND.dac"));
        // O jogo base é fallback, não uma fonte adicional quando o principal já possui o DAC.
        if (!hasPrimary) addExisting(out, AndroidData.getBaseFile(ctx, "Config/AudioSND.dac"));
        return out;
    }

    /** StoryMode.ini em ordem de prioridade: principal (ou jogo base) e depois os extras ativos (Multiple e Loja). */
    static ArrayList<File> storyConfigFiles(Context ctx) {
        ArrayList<File> out = new ArrayList<File>();
        File primary = resolveIn(dir, "Config/StoryMode.ini");
        if (primary != null && primary.isFile()) addExisting(out, primary);
        else addExisting(out, AndroidData.getBaseFile(ctx, "Config/StoryMode.ini"));
        for (File root : multipleDirs) addExisting(out, resolveIn(root, "Config/StoryMode.ini"));
        return out;
    }

    /** Marca que separa o StoryMode.ini principal de cada extra; os leitores do Story acrescentam em vez de substituir. */
    public static final String STORY_EXTRA_MARK = ";@extra";

    /**
     * StoryMode.ini completo: o principal, depois cada extra precedido de {@link #STORY_EXTRA_MARK}.
     * Sem texto mesclado: linhas iguais (ex.: fights=1) continuam em cada bloco.
     */
    public static java.io.InputStream openStory(Context ctx) {
        try {
            ArrayList<File> files = storyConfigFiles(ctx);
            java.io.ByteArrayOutputStream bo = new java.io.ByteArrayOutputStream();
            for (int i = 0; i < files.size(); i++) {
                if (i > 0) bo.write(("\n" + STORY_EXTRA_MARK + "\n").getBytes("UTF-8"));
                FileInputStream in = new FileInputStream(files.get(i));
                try {
                    byte[] buf = new byte[8192];
                    int r;
                    while ((r = in.read(buf)) > 0) bo.write(buf, 0, r);
                } finally { in.close(); }
                bo.write('\n');
            }
            return new java.io.ByteArrayInputStream(bo.toByteArray());
        } catch (Throwable t) {
            LogUtil.log("ModLoader.openStory: " + t);
            return null;
        }
    }

    private static void addExisting(ArrayList<File> out, File f) {
        if (f != null && f.isFile() && !out.contains(f)) out.add(f);
    }

    // ------------------------------------------------------------------ musicas de GROUP { pasta }

    static final String[] AUDIO_EXT = {".ogg", ".opus", ".mp3", ".m4a", ".aac", ".wav", ".flac"};

    static boolean isAudioFile(String name) {
        String n = name.toLowerCase(Locale.ROOT);
        for (String e : AUDIO_EXT) if (n.endsWith(e)) return true;
        return false;
    }

    /** Pastas declaradas em GROUP { ... } de um AudioSND.dac, ja resolvidas contra a raiz de dados dele. */
    static ArrayList<File> groupFolders(File config) {
        ArrayList<File> out = new ArrayList<File>();
        BufferedReader reader = null;
        try {
            reader = new BufferedReader(new InputStreamReader(new FileInputStream(config), "UTF-8"));
            File root = config.getParentFile() == null ? null : config.getParentFile().getParentFile();
            if (root == null) return out;
            String line;
            boolean inGroup = false;
            while ((line = reader.readLine()) != null) {
                String v = line.trim();
                if (v.length() == 0 || v.startsWith("//") || v.startsWith("#")) continue;
                if (v.toUpperCase(Locale.ROOT).startsWith("GROUP")) {
                    inGroup = v.indexOf("{") >= 0;
                    String inline = v.substring(v.indexOf("{") + 1).replace("}", "").trim();
                    if (inline.length() > 0) out.add(new File(root, inline.replace("\\", "/")));
                    if (v.indexOf("}") >= 0) inGroup = false;
                    continue;
                }
                if (inGroup) {
                    int close = v.indexOf("}");
                    String part = (close >= 0 ? v.substring(0, close) : v).trim();
                    if (part.length() > 0) out.add(new File(root, part.replace("\\", "/")));
                    if (close >= 0) inGroup = false;
                }
            }
        } catch (Throwable t) {
            LogUtil.log("ModLoader.groupFolders " + config + ": " + t);
        } finally {
            if (reader != null) try { reader.close(); } catch (Throwable ignored) {}
        }
        return out;
    }

    /** Acha o arquivo de uma musica importada por GROUP (qualquer extensao de audio). null = nao e de GROUP. */
    public static File findTrack(Context ctx, String name) {
        if (name == null || name.length() == 0) return null;
        try {
            for (File config : audioConfigFiles(ctx)) {
                for (File folder : groupFolders(config)) {
                    File[] files = folder.listFiles();
                    if (files == null) continue;
                    for (File f : files) {
                        if (!f.isFile() || !isAudioFile(f.getName())) continue;
                        String n = f.getName();
                        if (n.substring(0, n.lastIndexOf('.')).equals(name)) return f;
                    }
                }
            }
        } catch (Throwable t) {
            LogUtil.log("ModLoader.findTrack " + name + ": " + t);
        }
        return null;
    }

    /** true se algum AudioSND.dac ativo tem $SND_ ou uma pasta GROUP com musicas. */
    public static boolean hasAudioTracks(Context ctx) {
        try {
            for (File config : audioConfigFiles(ctx)) {
                if (!MenuKit.readEntries(config, "$SND_").isEmpty()) return true;
                for (File folder : groupFolders(config)) {
                    File[] files = folder.listFiles();
                    if (files == null) continue;
                    for (File f : files) if (f.isFile() && isAudioFile(f.getName())) return true;
                }
            }
        } catch (Throwable t) {
            LogUtil.log("ModLoader.hasAudioTracks: " + t);
        }
        return false;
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
                    if (!k.isDirectory() || k.getName().startsWith(".") || k.getName().toLowerCase().equals("base")) continue;
                    list.add(readMod(ctx, k));
                    count++;
                }
            }
            // mods inteiros comprados na loja (Store/Extras/Mods): sempre [Multiple]
            for (StoreExtras.Pack p : StoreExtras.ownedMods(ctx)) {
                ModEntry m = readMod(ctx, p.dir);
                m.id = STORE_MOD_PREFIX + p.id;
                if (p.name.length() > 0) m.name = p.name;
                if (p.author.length() > 0) m.author = p.author;
                if (p.desc.length() > 0) m.desc = p.desc;
                if (p.icon != null) m.icon = p.icon;
                m.multiple = true;
                list.add(m);
                count++;
            }
        } catch (Throwable t) {
            LogUtil.log("ModLoader.scan: " + t);
        }
        mods = list;
        return count;
    }

    /** Usa a raiz quando Dump/ está ao lado de assets/; os demais arquivos recorrem a assets/. */
    public static File dataDir(File folder) {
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
        try {
            File ini = new File(folder, "mod.ini");
            if (ini.isFile()) {
                BufferedReader br = new BufferedReader(new InputStreamReader(new FileInputStream(ini), "UTF-8"));
                try { String line; while ((line = br.readLine()) != null) {
                    int eq = line.indexOf("=");
                    if (eq > 0 && line.substring(0, eq).trim().equalsIgnoreCase("Multiple"))
                        m.multiple = "true".equalsIgnoreCase(line.substring(eq + 1).trim());
                }} finally { br.close(); }
            }
        } catch (Throwable ignored) {}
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
        ArrayList<File> extras = new ArrayList<File>();
        for (String extraId : selectedMultiple) {
            if (extraId.startsWith(STORE_MOD_PREFIX)) {
                File sd = StoreExtras.ownedModData(ctx, extraId.substring(STORE_MOD_PREFIX.length()));
                if (sd != null && sd.isDirectory()) extras.add(sd);
                continue;
            }
            File folder = new File(AndroidData.getBaseFile(ctx, "Mods"), extraId);
            if (folder.isDirectory()) extras.add(dataDir(folder));
        }
        multipleDirs = extras;
        StoreExtras.applyOwned(ctx);   // cenários, subchars e sagas comprados na loja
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
        selectedMultiple.clear();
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
        TextView hint = ExtraModes.label(ctx, tr(
                "Mods [Multiple] sao marcados e somados ao mod principal. Marque-os e depois toque em um mod normal (ou em Jogo base).",
                "[Multiple] mods are ticked and added on top of the main mod. Tick them, then tap a normal mod (or Base game)."),
                13, 0xFF9FD8FF, false);
        hint.setGravity(Gravity.LEFT);
        col.addView(hint, new LinearLayout.LayoutParams(pageWidth(ctx), ViewGroup.LayoutParams.WRAP_CONTENT));
        for (int i = 0; i < mods.size(); i++) {
            final ModEntry m = mods.get(i);
            m.checked = selectedMultiple.contains(m.id);
            final View[] holder = new View[1];
            holder[0] = row(ctx, m, m.id.equals(last), new Runnable() {
                public void run() {
                    if (m.multiple) {
                        // Atualiza so esta linha: reconstruir a pagina inteira reiniciava a tela e a rolagem.
                        if (m.checked) selectedMultiple.remove(m.id); else selectedMultiple.add(m.id);
                        m.checked = !m.checked;
                        refreshRow(holder[0], m);
                    } else pick(ctx, m, then);
                }
            });
            col.addView(holder[0], rowParams(ctx));
        }
        ScrollView sv = new ScrollView(ctx);
        sv.addView(col, new ScrollView.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT));
        root.addView(sv, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        ExtraModes.backAction = null;
        ExtraModes.closeDialog();
        ExtraModes.setContent(ctx, root);
    }

    /** Troca so o "[x]/[ ]" e a borda da linha de um mod Multiple. */
    static void refreshRow(View row, ModEntry m) {
        try {
            View tag = row.findViewWithTag("modname");
            if (tag instanceof TextView)
                ((TextView) tag).setText((m.checked ? "[x] " : "[ ] ") + "[Multiple] " + m.name);
            GradientDrawable g = new GradientDrawable();
            g.setColor(m.checked ? 0xCC0B4A2A : 0xCC0B2A4A);
            g.setStroke(ExtraModes.dp(row.getContext(), m.checked ? 3 : 2), m.checked ? 0xFF5CFF8A : 0xFF39C6FF);
            g.setCornerRadius(ExtraModes.dp(row.getContext(), 10));
            row.setBackground(g);
        } catch (Throwable t) {
            LogUtil.log("ModLoader.refreshRow: " + t);
        }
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
        if (m.multiple && m.checked) { g.setColor(0xCC0B4A2A); g.setStroke(ExtraModes.dp(ctx, 3), 0xFF5CFF8A); }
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
        TextView name = ExtraModes.label(ctx, (m.multiple ? (m.checked ? "[x] " : "[ ] ") + "[Multiple] " : "") + m.name, 18, Color.WHITE, true);
        name.setGravity(Gravity.LEFT);
        name.setTag("modname");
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
