package com.gdgohan.tapbattle.apk;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.OutputStreamWriter;
import java.io.BufferedWriter;
import java.util.ArrayList;
import java.util.Collection;
import java.util.HashSet;
import java.util.Locale;
import java.util.Set;
import java.util.regex.Matcher;
import java.util.regex.Pattern;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;

/**
 * Instala um pacote da loja online (zip) em Store/Extras/<Tipo>/<id>/ (sem dependencias de Android).
 *
 * O zip pode ter o pack.ini na raiz ou dentro de uma unica pasta. O instalador:
 *  - extrai com protecao contra caminhos fora da pasta (../, absolutos) e limites de tamanho/quantidade;
 *  - forca Type= e Id= do catalogo no pack.ini (e Price= se o catalogo trouxe um);
 *  - cenario: se o BackId do zip ja esta em uso, renumera para o proximo livre
 *    (assets/backNN.pac, assets/Dump/backNN/, linhas $BACK_:NN= do BackNo.dac e BackId= do pack.ini);
 *  - troca a instalacao antiga so no fim, depois de tudo certo (falha = nada muda).
 */
final class ExtrasInstaller {
    private ExtrasInstaller() {}

    static final long MAX_TOTAL_BYTES = 300L * 1024 * 1024;
    static final int MAX_ENTRIES = 20000;

    private static final Pattern ID = Pattern.compile("^[A-Za-z0-9_\\-]{1,48}$");
    private static final Pattern BACK_PAC = Pattern.compile("^back(\\d+)\\.pac$", Pattern.CASE_INSENSITIVE);
    private static final Pattern EXTRA_HEADER = Pattern.compile("^\\s*(stage|subchar|saga|mod)\\s*:\\s*([A-Za-z0-9_\\-]+)\\s*$", Pattern.CASE_INSENSITIVE);

    /** "[stage:glass_stage]" -> {type, id}; null se nao for cabecalho de extra. */
    static String[] parseExtraHeader(String inner) {
        if (inner == null) return null;
        Matcher m = EXTRA_HEADER.matcher(inner);
        if (!m.matches()) return null;
        return new String[]{m.group(1).toLowerCase(Locale.ROOT), m.group(2)};
    }

    static boolean validId(String id) {
        return id != null && ID.matcher(id).matches();
    }

    /** Stages, SubChars, Sagas. */
    static String typeFolder(String type) {
        if ("stage".equals(type)) return "Stages";
        if ("subchar".equals(type)) return "SubChars";
        if ("saga".equals(type)) return "Sagas";
        if ("mod".equals(type)) return "Mods";
        return null;
    }

    static File packDir(File extrasRoot, String type, String id) {
        return new File(new File(extrasRoot, typeFolder(type)), id);
    }

    /** Maior numero de backNN.pac entre os nomes + 1 (0 se nao houver). */
    static int nextBackId(Collection<Integer> taken) {
        int max = -1;
        for (Integer i : taken) if (i != null && i > max) max = i;
        return max + 1;
    }

    /** Numeros de backNN.pac presentes em uma lista de nomes de arquivo. */
    static Set<Integer> backIdsIn(Iterable<String> names) {
        Set<Integer> out = new HashSet<Integer>();
        if (names == null) return out;
        for (String n : names) {
            if (n == null) continue;
            Matcher m = BACK_PAC.matcher(n.trim());
            if (!m.matches()) continue;
            try { out.add(Integer.parseInt(m.group(1))); } catch (NumberFormatException ignored) {}
        }
        return out;
    }

    /** BackId de todos os cenarios ja instalados em Stages/, menos o de {@code exceptId} (reinstalacao). */
    static Set<Integer> installedBackIds(File extrasRoot, String exceptId) {
        Set<Integer> out = new HashSet<Integer>();
        File[] kids = new File(extrasRoot, "Stages").listFiles();
        if (kids == null) return out;
        for (File k : kids) {
            if (!k.isDirectory() || k.getName().startsWith(".") || k.getName().equals(exceptId)) continue; // .tmp_/.old_ sao da instalacao em curso
            String v = readKey(new File(k, "pack.ini"), "BackId");
            if (v == null) continue;
            try { out.add(Integer.parseInt(v.trim())); } catch (NumberFormatException ignored) {}
        }
        return out;
    }

    /**
     * Instala. {@code baseBackIds} = backNN.pac do jogo base (pasta de dados + assets).
     * @return a pasta final do pacote.
     */
    static File install(InputStream zip, File extrasRoot, String type, String id, String price,
                        Set<Integer> baseBackIds) throws IOException {
        if (typeFolder(type) == null) throw new IOException("tipo invalido: " + type);
        if (!validId(id)) throw new IOException("id invalido: " + id);
        File typeDir = new File(extrasRoot, typeFolder(type));
        if (!typeDir.isDirectory() && !typeDir.mkdirs()) throw new IOException("nao criou " + typeDir);
        File tmp = new File(typeDir, ".tmp_" + id);
        deleteTree(tmp);
        if (!tmp.mkdirs()) throw new IOException("nao criou " + tmp);
        try {
            extract(zip, tmp);
            File root = findPackRoot(tmp);
            if (root == null) throw new IOException("zip sem pack.ini (ou mod.ini)");
            File ini = new File(root, "pack.ini");
            File modIni = new File(root, "mod.ini");
            if ("mod".equals(type)) {
                // mod inteiro: o mod.ini precisa declarar Multiple=true; o pack.ini e criado a partir dele se faltar
                if (!"true".equalsIgnoreCase(readKey(modIni, "Multiple"))) throw new IOException("mod.ini sem Multiple=true");
                if (!ini.isFile()) {
                    ArrayList<String> init = new ArrayList<String>();
                    String[] keys = {"Name", "Author", "Description", "Icon"};
                    for (String k : keys) { String v = readKey(modIni, k); if (v != null) init.add(k + "=" + v); }
                    writeLines(ini, init);
                }
            } else if (!ini.isFile()) {
                throw new IOException("zip sem pack.ini");
            }
            setKey(ini, "Type", type);
            setKey(ini, "Id", id);
            if (price != null && price.trim().length() > 0) setKey(ini, "Price", price.trim());
            if ("stage".equals(type)) fixStage(root, id, extrasRoot, baseBackIds, readKey(new File(packDir(extrasRoot, type, id), "pack.ini"), "BackId"));

            File dest = new File(typeDir, id);
            File old = new File(typeDir, ".old_" + id);
            deleteTree(old);
            if (dest.exists() && !dest.renameTo(old)) throw new IOException("nao trocou a instalacao antiga");
            if (!root.renameTo(dest)) {
                if (old.exists()) old.renameTo(dest);
                throw new IOException("nao moveu para " + dest);
            }
            deleteTree(old);
            return dest;
        } finally {
            deleteTree(tmp);
        }
    }

    // ------------------------------------------------------------------ cenario

    /** {@code previousBackId} = BackId da instalacao anterior do mesmo id (reinstalar mantem o numero, se ainda estiver livre). */
    private static void fixStage(File root, String id, File extrasRoot, Set<Integer> baseBackIds, String previousBackId) throws IOException {
        File ini = new File(root, "pack.ini");
        File data = new File(root, "assets").isDirectory() ? new File(root, "assets") : root;
        String v = readKey(ini, "BackId");
        int old;
        try { old = Integer.parseInt(v == null ? "" : v.trim()); } catch (NumberFormatException e) { throw new IOException("pack.ini sem BackId valido"); }
        if (old < 0 || old > 99) throw new IOException("BackId fora de 0..99");
        File oldDump = new File(new File(data, "Dump"), "back" + two(old));
        if (!oldDump.isDirectory()) throw new IOException("sem Dump/back" + two(old) + " no pacote");

        Set<Integer> taken = new HashSet<Integer>(baseBackIds);
        taken.addAll(installedBackIds(extrasRoot, id));
        int nu = old;
        if (taken.contains(old)) {
            int prev = -1;
            try { prev = Integer.parseInt(previousBackId == null ? "" : previousBackId.trim()); } catch (NumberFormatException ignored) {}
            nu = (prev >= 0 && prev <= 99 && !taken.contains(prev)) ? prev : nextBackId(taken);
        }
        if (nu > 99) throw new IOException("sem numero de cenario livre");

        if (nu != old) {
            File newDump = new File(new File(data, "Dump"), "back" + two(nu));
            if (newDump.exists()) throw new IOException("Dump/back" + two(nu) + " ja existe no pacote");
            if (!oldDump.renameTo(newDump)) throw new IOException("nao renomeou Dump/back" + two(old));
            File oldPac = new File(data, "back" + two(old) + ".pac");
            if (oldPac.exists()) oldPac.delete();
            rewriteBackNo(new File(new File(data, "Config"), "BackNo.dac"), old, nu);
            setKey(ini, "BackId", String.valueOf(nu));
        }
        File pac = new File(data, "back" + two(nu) + ".pac");
        if (!pac.exists() && !pac.createNewFile()) throw new IOException("nao criou " + pac.getName());
    }

    private static void rewriteBackNo(File f, int old, int nu) throws IOException {
        if (!f.isFile()) return;
        ArrayList<String> lines = readLines(f);
        String from = "$BACK_:" + old + "=";
        for (int i = 0; i < lines.size(); i++) {
            String t = lines.get(i).trim();
            if (t.startsWith(from)) lines.set(i, "$BACK_:" + nu + "=" + t.substring(from.length()));
        }
        writeLines(f, lines);
    }

    private static String two(int n) { return n < 10 ? "0" + n : String.valueOf(n); }

    // ------------------------------------------------------------------ zip

    private static void extract(InputStream in, File dest) throws IOException {
        String base = dest.getCanonicalPath() + File.separator;
        ZipInputStream zis = new ZipInputStream(in);
        long total = 0;
        int count = 0;
        ZipEntry e;
        byte[] buf = new byte[16384];
        while ((e = zis.getNextEntry()) != null) {
            if (++count > MAX_ENTRIES) throw new IOException("zip com arquivos demais");
            String name = e.getName().replace('\\', '/');
            if (name.startsWith("/") || name.contains("../") || name.equals("..") || name.indexOf(':') >= 0)
                throw new IOException("caminho invalido no zip: " + name);
            File out = new File(dest, name);
            if (!out.getCanonicalPath().startsWith(base)) throw new IOException("caminho fora da pasta: " + name);
            if (e.isDirectory()) { out.mkdirs(); continue; }
            File parent = out.getParentFile();
            if (parent != null && !parent.isDirectory() && !parent.mkdirs()) throw new IOException("nao criou " + parent);
            FileOutputStream fos = new FileOutputStream(out);
            try {
                int r;
                while ((r = zis.read(buf)) > 0) {
                    total += r;
                    if (total > MAX_TOTAL_BYTES) throw new IOException("zip grande demais");
                    fos.write(buf, 0, r);
                }
            } finally { fos.close(); }
        }
    }

    /** Pasta que tem o pack.ini: a propria, ou a unica subpasta. */
    private static File findPackRoot(File tmp) {
        if (new File(tmp, "pack.ini").isFile() || new File(tmp, "mod.ini").isFile()) return tmp;
        File[] kids = tmp.listFiles();
        if (kids != null && kids.length == 1 && kids[0].isDirectory()
                && (new File(kids[0], "pack.ini").isFile() || new File(kids[0], "mod.ini").isFile())) return kids[0];
        return null;
    }

    // ------------------------------------------------------------------ ini / arquivos

    static String readKey(File ini, String key) {
        if (ini == null || !ini.isFile()) return null;
        try {
            for (String l : readLines(ini)) {
                int eq = l.indexOf('=');
                if (eq > 0 && l.substring(0, eq).trim().equalsIgnoreCase(key)) return l.substring(eq + 1).trim();
            }
        } catch (IOException ignored) {}
        return null;
    }

    /** Troca o valor de {@code key} (ou acrescenta a linha). */
    static void setKey(File ini, String key, String value) throws IOException {
        ArrayList<String> lines = ini.isFile() ? readLines(ini) : new ArrayList<String>();
        boolean done = false;
        for (int i = 0; i < lines.size(); i++) {
            String l = lines.get(i);
            int eq = l.indexOf('=');
            if (eq > 0 && l.substring(0, eq).trim().equalsIgnoreCase(key)) {
                if (!done) { lines.set(i, key + "=" + value); done = true; }
                else { lines.remove(i); i--; }
            }
        }
        if (!done) lines.add(key + "=" + value);
        writeLines(ini, lines);
    }

    static ArrayList<String> readLines(File f) throws IOException {
        ArrayList<String> out = new ArrayList<String>();
        BufferedReader br = new BufferedReader(new InputStreamReader(new FileInputStream(f), "UTF-8"));
        try {
            String l;
            boolean first = true;
            while ((l = br.readLine()) != null) {
                if (first && l.length() > 0 && l.charAt(0) == '\uFEFF') l = l.substring(1);
                first = false;
                out.add(l);
            }
        } finally { br.close(); }
        return out;
    }

    static void writeLines(File f, ArrayList<String> lines) throws IOException {
        BufferedWriter w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(f), "UTF-8"));
        try {
            for (String l : lines) { w.write(l); w.write('\n'); }
        } finally { w.close(); }
    }

    static void deleteTree(File f) {
        if (f == null || !f.exists()) return;
        File[] kids = f.isDirectory() ? f.listFiles() : null;
        if (kids != null) for (File k : kids) deleteTree(k);
        f.delete();
    }
}
