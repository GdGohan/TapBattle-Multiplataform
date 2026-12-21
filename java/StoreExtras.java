package com.gdgohan.tapbattle.apk;

import android.content.Context;

import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStreamReader;
import java.io.OutputStreamWriter;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.HashSet;
import java.util.Locale;
import java.util.Set;

/**
 * Conteudo extra da loja: cenarios, subchars e sagas comprados com Zeni.
 *
 * Fica numa pasta propria, separada dos arquivos da loja (Store/CharDescription.txt etc.):
 *
 *   Store/Extras/
 *     Stages/<pacote>/    pack.ini + icon.png + assets/...   (Type=stage)
 *     SubChars/<pacote>/  pack.ini + icon.png + assets/...   (Type=subchar)
 *     Sagas/<pacote>/     pack.ini + icon.png + assets/...   (Type=saga)
 *
 * Um pacote e uma pasta no mesmo formato de um mod [Multiple] (mod.ini + assets/), com 3 chaves a mais no pack.ini:
 * Type=, Price= e (so cenario) BackId=. Pastas que comecam com "_" ou "." sao ignoradas.
 * Pacote comprado entra em {@link ModLoader#multipleDirs}: o mesmo caminho do AudioSND.dac.
 * Os dados dele ficam em assets/ (Config/BackNo.dac, Config/CharTransformation.dac, Config/StoryMode.ini, Dump/...).
 *
 * pack.ini:
 *   Type=stage|subchar|saga       (se faltar, vale o nome da pasta pai: Stages, SubChars, Sagas)
 *   Id=glass_stage                (opcional; senao o nome da pasta)
 *   Name=  Author=  Description=  Icon=icon.png
 *   Price=12.5                    (Zeni; 0 = gratis, ja vem liberado)
 *   BackId=11                     (cenario: numero do backNN; tem de existir assets/backNN.pac, de 0 bytes como no modo Dump)
 *   Char=0                        (subchar: so informativo, mostra para qual personagem e a forma)
 *
 * Compras ficam em Config/StoreExtras.sav (jogo base, vale para qualquer mod ativo): uma linha "owned=<id>" por pacote.
 */
public final class StoreExtras {
    private StoreExtras() {}

    public static final String TYPE_STAGE = "stage";
    public static final String TYPE_SUBCHAR = "subchar";
    public static final String TYPE_SAGA = "saga";
    public static final String TYPE_MOD = "mod";   // mod [Multiple] inteiro; aparece na tela de mods quando comprado

    static final String ROOT = "Store/Extras";
    static final String SAVE = "Config/StoreExtras.sav";

    /** Pastas de dados que a loja adicionou ao ModLoader (para tirar/recolocar sem mexer nos mods Multiple do jogador). */
    private static final ArrayList<File> applied = new ArrayList<File>();

    public static final class Pack {
        public String id = "";
        public String type = "";
        public String name = "";
        public String author = "";
        public String desc = "";
        public String forChar = "";
        public double price;
        public int backId = -1;
        public File dir;   // pasta do pacote
        public File data;  // pasta de dados (assets/ se existir)
        public File icon;
        public boolean owned;
        public String key = "";        // chave no save: o id; para pacote de mod, "<mod>:<id>"
        public boolean fromMod;        // veio do Store/Extras do mod ativo

        public String typeLabel() {
            if (TYPE_STAGE.equals(type)) return "Stage";
            if (TYPE_SUBCHAR.equals(type)) return "SubChar";
            if (TYPE_SAGA.equals(type)) return "Saga";
            if (TYPE_MOD.equals(type)) return "Mod";
            return type;
        }
    }

    // ------------------------------------------------------------------ listar

    /**
     * Le Store/Extras do mod ativo (se houver) e do jogo base e devolve os pacotes validos (ordem: tipo, depois nome).
     * Marca os ja comprados. Com o mesmo id, o pacote do mod vale no lugar do do jogo base.
     */
    public static ArrayList<Pack> scan(Context ctx) {
        ArrayList<Pack> out = new ArrayList<Pack>();
        try {
            Set<String> owned = readOwned(ctx);
            Set<String> ids = new HashSet<String>();
            File modDir = ModLoader.dir;
            String modId = ModLoader.active;
            if (modDir != null && modId != null && modId.length() > 0) {
                scanRoot(ctx, new File(modDir, ROOT), modId + ":", out, ids, owned);
            }
            // mods [Multiple] marcados na tela de mods: o Store/Extras deles tambem entra na loja
            // (antes so o mod ativo era lido, entao um mod Multiple nunca mostrava cenarios/sagas)
            for (File md : new ArrayList<File>(ModLoader.multipleDirs)) {
                if (md == null || applied.contains(md) || md.equals(modDir)) continue;
                String mid = multipleModId(md);
                if (mid.length() == 0) continue;
                File root = new File(md, ROOT);
                if (!root.isDirectory()) root = new File(new File(md, "assets"), ROOT);
                scanRoot(ctx, root, mid + ":", out, ids, owned);
            }
            scanRoot(ctx, AndroidData.getBaseFile(ctx, ROOT), "", out, ids, owned);
            java.util.Collections.sort(out, new Comparator<Pack>() {
                public int compare(Pack x, Pack y) {
                    int c = x.type.compareTo(y.type);
                    return c != 0 ? c : x.name.compareToIgnoreCase(y.name);
                }
            });
        } catch (Throwable t) {
            LogUtil.log("StoreExtras.scan: " + t);
        }
        return out;
    }

    /** Id (nome da pasta em Mods/) de um mod Multiple, a partir da pasta de dados dele (que pode ser .../<mod>/assets). */
    private static String multipleModId(File dataDir) {
        File f = dataDir;
        if (f.getName().equalsIgnoreCase("assets") && f.getParentFile() != null) f = f.getParentFile();
        return f.getName();
    }

    /** keyPrefix: "" no jogo base; "<mod>:" no Store/Extras de um mod (a compra vale so para aquele mod). */
    private static void scanRoot(Context ctx, File root, String keyPrefix, ArrayList<Pack> out, Set<String> ids, Set<String> owned) {
        File[] top = root.listFiles();
        if (top == null) return;
        for (File a : sorted(top)) {
            if (!a.isDirectory() || skip(a)) continue;
            if (isPack(a)) {
                add(ctx, out, ids, owned, a, "", keyPrefix);
            } else {
                File[] kids = a.listFiles();
                if (kids == null) continue;
                for (File b : sorted(kids)) {
                    if (b.isDirectory() && !skip(b) && isPack(b)) add(ctx, out, ids, owned, b, a.getName(), keyPrefix);
                }
            }
        }
    }

    private static File[] sorted(File[] f) {
        Arrays.sort(f, new Comparator<File>() {
            public int compare(File a, File b) { return a.getName().compareToIgnoreCase(b.getName()); }
        });
        return f;
    }

    private static boolean skip(File f) {
        String n = f.getName();
        return n.startsWith("_") || n.startsWith(".");
    }

    private static boolean isPack(File d) {
        return new File(d, "pack.ini").isFile() || new File(d, "mod.ini").isFile();
    }

    private static void add(Context ctx, ArrayList<Pack> out, Set<String> ids, Set<String> owned, File dir, String parent, String keyPrefix) {
        Pack p = readPack(dir, parent);
        if (p == null) return;
        p.fromMod = keyPrefix.length() > 0;
        p.key = keyPrefix + p.id;
        if (p.fromMod && TYPE_MOD.equals(p.type)) {
            LogUtil.log("StoreExtras: " + dir + " e um mod dentro de um mod (ignorado)");
            return;
        }
        if (ids.contains(p.id)) {
            LogUtil.log("StoreExtras: id repetido '" + p.id + "' em " + dir + " (ignorado)");
            return;
        }
        if (TYPE_MOD.equals(p.type)) {
            if (!"true".equalsIgnoreCase(ExtrasInstaller.readKey(new File(p.dir, "mod.ini"), "Multiple"))) {
                LogUtil.log("StoreExtras: " + dir + " sem Multiple=true no mod.ini (ignorado)");
                return;
            }
        }
        if (TYPE_STAGE.equals(p.type)) {
            if (p.backId < 0) { LogUtil.log("StoreExtras: " + dir + " sem BackId= (ignorado)"); return; }
            String pac = "back" + (p.backId < 10 ? "0" : "") + p.backId + ".pac";
            if (!new File(p.data, pac).isFile()) { LogUtil.log("StoreExtras: " + dir + " sem " + pac + " em assets/ (ignorado)"); return; }
            if (AndroidData.getBaseFile(ctx, pac).isFile() || (ModLoader.dir != null && new File(ModLoader.dir, pac).isFile())) {
                LogUtil.log("StoreExtras: BackId " + p.backId + " ja existe no jogo base (" + dir + ", ignorado)");
                return;
            }
            for (Pack q : out) {
                if (TYPE_STAGE.equals(q.type) && q.backId == p.backId) {
                    LogUtil.log("StoreExtras: BackId " + p.backId + " repetido em " + dir + " (ignorado)");
                    return;
                }
            }
        }
        p.owned = p.price <= 0 || owned.contains(p.key);
        ids.add(p.id);
        out.add(p);
    }

    private static Pack readPack(File dir, String parent) {
        Pack p = new Pack();
        p.dir = dir;
        File assets = new File(dir, "assets");
        p.data = assets.isDirectory() ? assets : dir;
        p.id = dir.getName();
        if (new File(dir, "mod.ini").isFile() && !new File(dir, "pack.ini").isFile()) p.data = ModLoader.dataDir(dir);
        p.name = dir.getName();
        String iconName = null;
        String p0 = parent.toLowerCase(Locale.ROOT);
        if (p0.startsWith("stage")) p.type = TYPE_STAGE;
        else if (p0.startsWith("subchar")) p.type = TYPE_SUBCHAR;
        else if (p0.startsWith("saga")) p.type = TYPE_SAGA;
        else if (p0.startsWith("mod")) p.type = TYPE_MOD;
        File ini = new File(dir, "pack.ini");
        if (!ini.isFile()) ini = new File(dir, "mod.ini");
        BufferedReader br = null;
        try {
            br = new BufferedReader(new InputStreamReader(new FileInputStream(ini), "UTF-8"));
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.length() == 0 || line.startsWith(";") || line.startsWith("#") || line.startsWith("//")) continue;
                int eq = line.indexOf('=');
                if (eq <= 0) continue;
                String k = line.substring(0, eq).trim().toLowerCase(Locale.ROOT);
                String v = line.substring(eq + 1).trim();
                if (k.equals("type")) p.type = v.toLowerCase(Locale.ROOT);
                else if (k.equals("id")) { if (v.length() > 0) p.id = v; }
                else if (k.equals("name")) p.name = v;
                else if (k.equals("author")) p.author = v;
                else if (k.equals("description")) p.desc = v;
                else if (k.equals("icon")) iconName = v;
                else if (k.equals("char")) p.forChar = v;
                else if (k.equals("price")) {
                    try { p.price = Double.parseDouble(v.replace(',', '.')); } catch (Exception e) { p.price = 0; }
                } else if (k.equals("backid")) {
                    try { p.backId = Integer.parseInt(v); } catch (Exception e) { p.backId = -1; }
                }
            }
        } catch (Throwable t) {
            LogUtil.log("StoreExtras.readPack " + dir + ": " + t);
            return null;
        } finally {
            if (br != null) try { br.close(); } catch (Throwable ignored) {}
        }
        if (!TYPE_STAGE.equals(p.type) && !TYPE_SUBCHAR.equals(p.type) && !TYPE_SAGA.equals(p.type) && !TYPE_MOD.equals(p.type)) {
            LogUtil.log("StoreExtras: " + dir + " sem Type= valido (stage, subchar, saga ou mod)");
            return null;
        }
        String[] tries = {iconName, "icon.png", "mod_icon.png", "icon.jpg"};
        for (String t : tries) {
            if (t == null || t.length() == 0) continue;
            File f = new File(dir, t);
            if (f.isFile()) { p.icon = f; break; }
        }
        return p;
    }

    // ------------------------------------------------------------------ compras

    /** Debita o preco e libera o pacote. false = Zeni insuficiente (nada muda). */
    public static synchronized boolean buy(Context ctx, Pack p) {
        if (p == null) return false;
        if (p.owned) return true;
        if (TCBManajer.Zeni < p.price) return false;
        TCBManajer.Zeni = Math.round((TCBManajer.Zeni - p.price) * 100.0) / 100.0;
        Utility.saveZeni(TCBManajer.Zeni);
        Utility.loadZeni();
        writeOwned(ctx, p.key);
        p.owned = true;
        applyOwned(ctx);
        return true;
    }

    /**
     * Coloca os pacotes comprados em ModLoader.multipleDirs (depois dos mods Multiple do jogador, antes do jogo base).
     * Chamado no fim de ModLoader.activate e logo apos cada compra. Pode ser chamado varias vezes.
     */
    public static synchronized void applyOwned(Context ctx) {
        try {
            ArrayList<File> list = new ArrayList<File>(ModLoader.multipleDirs);
            list.removeAll(applied);
            applied.clear();
            for (Pack p : scan(ctx)) {
                if (!p.owned || p.data == null || TYPE_MOD.equals(p.type) || list.contains(p.data)) continue; // mod: o jogador liga na tela de mods
                list.add(p.data);
                applied.add(p.data);
            }
            ModLoader.multipleDirs = list;
            Utility.resetFileCounts(); // backNN.pac novos (cenário comprado) entram na contagem
        } catch (Throwable t) {
            LogUtil.log("StoreExtras.applyOwned: " + t);
        }
    }

    /** Mods inteiros comprados: a tela de mods os lista como [Multiple] (ModLoader.scan). */
    public static ArrayList<Pack> ownedMods(Context ctx) {
        ArrayList<Pack> out = new ArrayList<Pack>();
        for (Pack p : scan(ctx)) if (p.owned && TYPE_MOD.equals(p.type)) out.add(p);
        return out;
    }

    /** Pasta de dados de um mod comprado (para o ModLoader.activate), ou null. */
    public static File ownedModData(Context ctx, String id) {
        for (Pack p : ownedMods(ctx)) if (p.id.equals(id)) return ModLoader.dataDir(p.dir);
        return null;
    }

    // ------------------------------------------------------------------ save

    private static Set<String> readOwned(Context ctx) {
        Set<String> out = new HashSet<String>();
        File f = AndroidData.getBaseFile(ctx, SAVE);
        if (!f.isFile()) return out;
        BufferedReader br = null;
        try {
            br = new BufferedReader(new InputStreamReader(new FileInputStream(f), "UTF-8"));
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.startsWith("owned=")) out.add(line.substring(6).trim());
            }
        } catch (Throwable t) {
            LogUtil.log("StoreExtras.readOwned: " + t);
        } finally {
            if (br != null) try { br.close(); } catch (Throwable ignored) {}
        }
        return out;
    }

    private static void writeOwned(Context ctx, String id) {
        Set<String> all = readOwned(ctx);
        all.add(id);
        File f = AndroidData.getBaseFile(ctx, SAVE);
        BufferedWriter w = null;
        try {
            if (f.getParentFile() != null) f.getParentFile().mkdirs();
            w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(f), "UTF-8"));
            for (String s : all) { w.write("owned=" + s); w.newLine(); }
        } catch (Throwable t) {
            LogUtil.log("StoreExtras.writeOwned: " + t);
        } finally {
            if (w != null) try { w.close(); } catch (Throwable ignored) {}
        }
    }
}
