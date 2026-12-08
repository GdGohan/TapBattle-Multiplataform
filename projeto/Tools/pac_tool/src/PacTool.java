package tcb.pactool;

import com.zue.gd.util.CompileError;
import com.zue.gd.util.DumpCompleteness;
import com.zue.gd.util.ErrorReporter;
import com.zue.gd.util.PacBuilder;
import com.zue.gd.util.PacExtractor;
import com.zue.gd.util.RealPacBuilder;

import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.PrintStream;
import java.nio.file.Files;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;
import java.util.Locale;

/**
 * PacTool — o PacBuilder/RealPacBuilder/PacExtractor do jogo como ferramenta de
 * linha de comando, sem Android.
 *
 * Existe porque o jogo (e o app) compilam o Dump textual (.bin.txt/.cnv.txt/
 * .dac.txt) para binário e empacotam em .pac, mas os montadores JavaME só
 * sabiam ler .pac pronto. Com esta ferramenta eles tratam um mod que só tem a
 * pasta Dump (o mesmo formato que o modo Dump do jogo grava).
 *
 * Comandos:
 *   build   <pasta-do-pack> <saida.pac>    compila os textos e empacota
 *   pack    <pasta-do-pack> <saida.pac>    só empacota (sem compilar textos)
 *   dump    <arquivo.pac>   <pasta-saida>  extrai para <pasta-saida>/<pack>/ (texto + binários)
 *   dumpall <pasta-de-pacs> <pasta-saida>  dump de todos os .pac da pasta
 *   buildall <pasta-do-dump> <pasta-saida> build de cada subpasta (Dump/gamedata -> gamedata.pac)
 *   check   <arquivo.pac>                  dump + build e confere o round-trip byte a byte
 *   list    <arquivo.pac>                  lista os segmentos do .pac
 *   info    <pasta-do-pack>                o que o build faria nesta pasta
 *
 * Códigos de saída: 0 = ok; 1 = erro de execução; 2 = uso errado;
 * 3 = (só no check) round-trip divergente.
 */
public final class PacTool {

    private static final int EXIT_OK = 0;
    private static final int EXIT_ERROR = 1;
    private static final int EXIT_USAGE = 2;
    private static final int EXIT_DIVERGENT = 3;

    private static final int TYPE_PNG = 0x706E6700;
    private static final int TYPE_ACT = 0x61637400;
    private static final int TYPE_BIN = 0x62696E00;
    private static final int TYPE_CNV = 0x636E7600;
    private static final int TYPE_DAC = 0x64616300;
    private static final int TYPE_SPR = 0x73707200;
    private static final int TYPE_WAV = 0x77617600;
    private static final int TYPE_GDT = 0x67647400;
    private static final int TYPE_DAT = 0x64617400;
    private static final int TYPE_DB = 0x64620000;
    private static final int TYPE_VID = 0x76696400;
    private static final int TYPE_WEBP = 0x77656200;

    private static boolean verbose = false;

    private PacTool() {
    }

    public static void main(String[] args) {
        int code;
        try {
            code = run(args);
        } catch (Throwable t) {
            System.err.println("ERRO: " + describe(t));
            if (verbose) t.printStackTrace();
            code = EXIT_ERROR;
        }
        System.out.flush();
        System.exit(code);
    }

    private static int run(String[] args) throws Exception {
        if (args.length == 0) {
            usage(System.out);
            return EXIT_USAGE;
        }
        List<String> rest = new ArrayList<String>(Arrays.asList(args));
        String cmd = rest.remove(0).toLowerCase(Locale.ROOT);
        rest = stripFlags(rest);

        if (cmd.equals("build")) {
            need(rest, 2, "build <pasta-do-pack> <saida.pac>");
            return cmdBuild(new File(rest.get(0)), new File(rest.get(1)));
        }
        if (cmd.equals("pack")) {
            need(rest, 2, "pack <pasta-do-pack> <saida.pac>");
            return cmdPack(new File(rest.get(0)), new File(rest.get(1)));
        }
        if (cmd.equals("dump")) {
            need(rest, 2, "dump <arquivo.pac> <pasta-saida>");
            return cmdDump(new File(rest.get(0)), new File(rest.get(1)));
        }
        if (cmd.equals("fill")) {
            need(rest, 2, "fill <arquivo.pac> <pasta-dump>");
            return cmdFill(new File(rest.get(0)), new File(rest.get(1)));
        }
        if (cmd.equals("dumpall")) {
            need(rest, 2, "dumpall <pasta-de-pacs> <pasta-saida>");
            return cmdDumpAll(new File(rest.get(0)), new File(rest.get(1)));
        }
        if (cmd.equals("buildall")) {
            need(rest, 2, "buildall <pasta-do-dump> <pasta-saida>");
            return cmdBuildAll(new File(rest.get(0)), new File(rest.get(1)));
        }
        if (cmd.equals("check")) {
            need(rest, 1, "check <arquivo.pac>");
            return cmdCheck(new File(rest.get(0)));
        }
        if (cmd.equals("list")) {
            need(rest, 1, "list <arquivo.pac>");
            return cmdList(new File(rest.get(0)));
        }
        if (cmd.equals("info")) {
            need(rest, 1, "info <pasta-do-pack>");
            return cmdInfo(new File(rest.get(0)));
        }
        if (cmd.equals("help") || cmd.equals("-h") || cmd.equals("--help")) {
            usage(System.out);
            return EXIT_OK;
        }
        System.err.println("Comando desconhecido: " + cmd);
        usage(System.err);
        return EXIT_USAGE;
    }

    // ------------------------------------------------------------------ build

    private static int cmdBuild(File packDir, File outPac) throws Exception {
        byte[] pac = buildPack(packDir);
        write(outPac, pac);
        System.out.println("ok " + outPac.getPath() + " " + pac.length + " bytes"
                + " (" + segmentCount(pac) + " segmentos)");
        return EXIT_OK;
    }

    /** Compila o pack numa cópia temporária (nunca mexe na pasta de origem) e devolve o .pac. */
    static byte[] buildPack(File packDir) throws Exception {
        requirePackDir(packDir);
        File tmp = Files.createTempDirectory("pactool-build").toFile();
        try {
            File work = new File(tmp, packDir.getName());
            copyTree(packDir, work);
            ErrorReporter reporter = new ErrorReporter();
            PacBuilder.build(work.getAbsolutePath(), null, null, reporter);
            printErrors(reporter);
            byte[] pac = RealPacBuilder.packFolder(work);
            if (pac == null || pac.length < 2) {
                throw new IOException("o pack ficou vazio: " + packDir);
            }
            return pac;
        } finally {
            deleteTree(tmp);
        }
    }

    private static int cmdPack(File packDir, File outPac) throws Exception {
        requirePackDir(packDir);
        byte[] pac = RealPacBuilder.packFolder(packDir);
        write(outPac, pac);
        System.out.println("ok " + outPac.getPath() + " " + pac.length + " bytes"
                + " (" + segmentCount(pac) + " segmentos, sem compilar textos)");
        return EXIT_OK;
    }

    private static int cmdBuildAll(File dumpRoot, File outDir) throws Exception {
        if (!dumpRoot.isDirectory()) throw new IOException("pasta nao encontrada: " + dumpRoot);
        List<File> packs = listPackFolders(dumpRoot);
        if (packs.isEmpty()) throw new IOException("nenhuma pasta de pack em " + dumpRoot);
        outDir.mkdirs();
        int ok = 0;
        for (File pack : packs) {
            File out = new File(outDir, pack.getName() + ".pac");
            try {
                byte[] pac = buildPack(pack);
                write(out, pac);
                System.out.println("ok " + out.getName() + " " + pac.length + " bytes");
                ok++;
            } catch (Throwable t) {
                System.err.println("ERRO " + pack.getName() + ": " + describe(t));
            }
        }
        System.out.println(ok + " de " + packs.size() + " pack(s) em " + outDir.getPath());
        return ok == packs.size() ? EXIT_OK : EXIT_ERROR;
    }

    // ------------------------------------------------------------------ dump

    private static int cmdDump(File pac, File outRoot) throws Exception {
        File dir = dumpPac(pac, outRoot);
        System.out.println("ok " + dir.getPath() + " (" + countFiles(dir) + " arquivos)");
        return EXIT_OK;
    }

    /**
     * Mesma regra do Compiler.loadSpecial: extrai o PAC numa temporária e copia para
     * a pasta do pack só os segmentos ausentes (arquivos existentes não são tocados).
     */
    private static int cmdFill(File pac, File dumpRoot) throws Exception {
        if (!pac.isFile()) throw new IOException("pac nao encontrado: " + pac);
        final String name = baseName(pac.getName());
        final String pacFileName = pac.getName();
        File projectFolder = new File(dumpRoot, name);
        if (DumpCompleteness.isComplete(projectFolder)) {
            System.out.println("ok " + projectFolder.getPath() + " (completo: nada a fazer)");
            return EXIT_OK;
        }
        File tmpRoot = Files.createTempDirectory("pactool-fill").toFile();
        try {
            copyFile(pac, new File(tmpRoot, pacFileName));
            final File base = tmpRoot;
            List<String> produced = DumpCompleteness.fillMissing(projectFolder,
                    new File(tmpRoot, name), new DumpCompleteness.Extractor() {
                        public void run() throws Exception {
                            PacExtractor.extract(base.getAbsolutePath(), pacFileName);
                        }
                    });
            System.out.println("ok " + projectFolder.getPath() + " (" + produced.size() + " segmentos previstos)");
            return EXIT_OK;
        } finally {
            deleteTree(tmpRoot);
        }
    }

    private static int cmdDumpAll(File pacDir, File outRoot) throws Exception {
        if (!pacDir.isDirectory()) throw new IOException("pasta nao encontrada: " + pacDir);
        File[] files = pacDir.listFiles();
        if (files == null) throw new IOException("nao consegui listar " + pacDir);
        Arrays.sort(files, BY_NAME);
        int ok = 0, total = 0;
        for (File f : files) {
            if (!f.isFile() || !f.getName().toLowerCase(Locale.ROOT).endsWith(".pac")) continue;
            total++;
            try {
                File dir = dumpPac(f, outRoot);
                System.out.println("ok " + f.getName() + " -> " + dir.getName());
                ok++;
            } catch (Throwable t) {
                System.err.println("ERRO " + f.getName() + ": " + describe(t));
            }
        }
        System.out.println(ok + " de " + total + " pac(s) extraido(s) em " + outRoot.getPath());
        return ok == total ? EXIT_OK : EXIT_ERROR;
    }

    /** Extrai um .pac para outRoot/<nome>/ com o mesmo formato do modo Dump do jogo. */
    static File dumpPac(File pac, File outRoot) throws Exception {
        if (!pac.isFile()) throw new IOException("pac nao encontrado: " + pac);
        String name = baseName(pac.getName());
        File tmp = Files.createTempDirectory("pactool-dump").toFile();
        try {
            File copy = new File(tmp, pac.getName());
            copyFile(pac, copy);
            PacExtractor.extract(tmp.getAbsolutePath(), pac.getName());
            File produced = new File(tmp, name);
            if (!produced.isDirectory()) {
                throw new IOException("o extrator nao gerou a pasta " + name + " (pac vazio ou invalido?)");
            }
            File out = new File(outRoot, name);
            deleteTree(out);
            copyTree(produced, out);
            return out;
        } finally {
            deleteTree(tmp);
        }
    }

    // ------------------------------------------------------------------ check

    /**
     * Round-trip completo: extrai o .pac, compila de volta e compara cada
     * segmento (tipo + bytes) com o original. A ORDEM pode mudar (o .pac
     * remontado sai em ordem de nome de arquivo), então a comparação é por
     * conteúdo, não por índice.
     */
    private static int cmdCheck(File pac) throws Exception {
        File tmp = Files.createTempDirectory("pactool-check").toFile();
        try {
            File dir = dumpPac(pac, tmp);
            byte[] original = read(pac);
            byte[] rebuilt = buildPack(dir);
            List<Segment> a = segments(original);
            List<Segment> b = segments(rebuilt);
            System.out.println("pac: " + pac.getName() + " (" + original.length + " bytes, "
                    + a.size() + " segmentos)");
            System.out.println("remontado: " + rebuilt.length + " bytes, " + b.size() + " segmentos");
            int diff = compareSegments(a, b);
            if (diff == 0) {
                System.out.println("OK: round-trip byte a byte identico");
                return EXIT_OK;
            }
            System.out.println("DIVERGENTE: " + diff + " segmento(s) diferente(s)");
            return EXIT_DIVERGENT;
        } finally {
            deleteTree(tmp);
        }
    }

    private static int compareSegments(List<Segment> a, List<Segment> b) {
        int diffs = 0;
        int max = Math.max(a.size(), b.size());
        for (int i = 0; i < max; i++) {
            Segment s1 = i < a.size() ? a.get(i) : null;
            Segment s2 = i < b.size() ? b.get(i) : null;
            if (s1 == null) {
                System.out.println("  + " + s2);
                diffs++;
            } else if (s2 == null) {
                System.out.println("  - " + s1);
                diffs++;
            } else if (s1.type != s2.type || !Arrays.equals(s1.data, s2.data)) {
                System.out.println("  ~ " + s1 + " -> " + s2);
                diffs++;
            }
        }
        return diffs;
    }

    // ------------------------------------------------------------------ list / info

    private static int cmdList(File pac) throws Exception {
        if (!pac.isFile()) throw new IOException("pac nao encontrado: " + pac);
        List<Segment> segs = segments(read(pac));
        System.out.println(pac.getName() + ": " + segs.size() + " segmentos");
        for (int i = 0; i < segs.size(); i++) {
            System.out.println(String.format("%3d  %-4s %8d bytes", i, typeName(segs.get(i).type),
                    segs.get(i).data.length));
        }
        return EXIT_OK;
    }

    private static int cmdInfo(File packDir) throws Exception {
        requirePackDir(packDir);
        File[] files = packDir.listFiles();
        if (files == null) throw new IOException("nao consegui listar " + packDir);
        Arrays.sort(files, BY_NAME);
        int binarios = 0, textos = 0, sprites = 0, ignorados = 0;
        for (File f : files) {
            String n = f.getName().toLowerCase(Locale.ROOT);
            if (f.isDirectory()) {
                if (n.endsWith(".spr")) sprites++;
                else ignorados++;
            } else if (isTextSource(n)) {
                textos++;
            } else if (RealPacBuilder.detectType(n) != -1) {
                binarios++;
            } else {
                ignorados++;
            }
        }
        System.out.println(packDir.getName() + ": " + binarios + " binario(s), " + textos
                + " texto(s) a compilar, " + sprites + " pasta(s) .spr, " + ignorados + " ignorado(s)");
        return EXIT_OK;
    }

    // ------------------------------------------------------------------ helpers

    private static void usage(PrintStream out) {
        out.println("PacTool — builder/extrator de .pac do Tap Battle (JavaME e mods)");
        out.println();
        out.println("Uso: java -jar PacTool.jar <comando> [opcoes]");
        out.println();
        out.println("  build    <pasta-do-pack>  <saida.pac>    compila os textos e empacota");
        out.println("  pack     <pasta-do-pack>  <saida.pac>    so empacota (sem compilar textos)");
        out.println("  dump     <arquivo.pac>    <pasta-saida>  extrai para <pasta-saida>/<pack>/");
        out.println("  dumpall  <pasta-de-pacs>  <pasta-saida>  dump de todos os .pac da pasta");
        out.println("  fill     <arquivo.pac>    <pasta-dump>    completa o dump: so os segmentos ausentes");
        out.println("  buildall <pasta-do-dump>  <pasta-saida>  Dump/gamedata -> gamedata.pac etc.");
        out.println("  check    <arquivo.pac>                   dump + build + confere o round-trip");
        out.println("  list     <arquivo.pac>                   lista os segmentos");
        out.println("  info     <pasta-do-pack>                 o que o build faria na pasta");
        out.println();
        out.println("Opcoes: -v/--verbose (detalhes e stack trace)");
        out.println("Saida: 0 ok, 1 erro, 2 uso errado, 3 round-trip divergente (check)");
    }

    private static List<String> stripFlags(List<String> args) {
        List<String> out = new ArrayList<String>();
        for (String a : args) {
            if (a.equals("-v") || a.equals("--verbose")) {
                verbose = true;
            } else {
                out.add(a);
            }
        }
        return out;
    }

    private static void need(List<String> args, int n, String use) {
        if (args.size() < n) {
            throw new IllegalArgumentException("faltam argumentos. Uso: " + use);
        }
    }

    private static void requirePackDir(File dir) throws IOException {
        if (dir == null || !dir.isDirectory()) {
            throw new IOException("pasta nao encontrada: " + dir);
        }
    }

    private static boolean isTextSource(String lowerName) {
        return lowerName.endsWith(".bin.txt") || lowerName.endsWith(".cnv.txt")
                || lowerName.endsWith(".dac.txt");
    }

    private static void printErrors(ErrorReporter reporter) {
        if (reporter == null) return;
        List<CompileError> errors = reporter.getErrors();
        for (CompileError e : errors) {
            if (verbose || e.severity == CompileError.Severity.ERROR) {
                System.err.println("aviso: " + e);
            }
        }
        if (!errors.isEmpty() && !verbose) {
            System.err.println("aviso: " + errors.size()
                    + " problema(s) de sintaxe/valor (rode com --verbose para ver todos)");
        }
    }

    private static String describe(Throwable t) {
        String m = t.getMessage();
        return m == null ? t.getClass().getSimpleName() : m;
    }

    private static String baseName(String fileName) {
        String n = fileName;
        int dot = n.lastIndexOf('.');
        if (dot > 0) n = n.substring(0, dot);
        return n;
    }

    /** Subpastas que parecem pack (têm binário, texto-fonte, .spr ou o marcador .dumpfmt). */
    private static List<File> listPackFolders(File root) {
        List<File> out = new ArrayList<File>();
        File[] subs = root.listFiles();
        if (subs == null) return out;
        Arrays.sort(subs, BY_NAME);
        for (File d : subs) {
            if (!d.isDirectory()) continue;
            String n = d.getName();
            if (n.equalsIgnoreCase("#HELP") || n.equalsIgnoreCase("_backup_formato_antigo")) continue;
            if (n.toLowerCase(Locale.ROOT).endsWith(".spr")) continue;
            if (looksLikePack(d)) out.add(d);
        }
        return out;
    }

    private static boolean looksLikePack(File dir) {
        File[] files = dir.listFiles();
        if (files == null) return false;
        for (File f : files) {
            String n = f.getName().toLowerCase(Locale.ROOT);
            if (f.isFile()) {
                if (isTextSource(n) || RealPacBuilder.detectType(n) != -1
                        || n.equals(".dumpfmt") || n.endsWith(".zip")) {
                    return true;
                }
            } else if (n.endsWith(".spr")) {
                return true;
            }
        }
        return false;
    }

    private static final Comparator<File> BY_NAME = new Comparator<File>() {
        @Override
        public int compare(File a, File b) {
            return a.getName().compareToIgnoreCase(b.getName());
        }
    };

    private static int segmentCount(byte[] pac) {
        return (pac.length < 2) ? 0 : (pac[0] & 0xFF) | ((pac[1] & 0xFF) << 8);
    }

    private static String typeName(int type) {
        if (type == TYPE_PNG) return "png";
        if (type == TYPE_ACT) return "act";
        if (type == TYPE_BIN) return "bin";
        if (type == TYPE_CNV) return "cnv";
        if (type == TYPE_DAC) return "dac";
        if (type == TYPE_SPR) return "spr";
        if (type == TYPE_WAV) return "wav";
        if (type == TYPE_GDT) return "gdt";
        if (type == TYPE_DAT) return "dat";
        if (type == TYPE_DB) return "db";
        if (type == TYPE_VID) return "vid";
        if (type == TYPE_WEBP) return "web";
        return String.format("%08X", type);
    }

    /** Segmentos de um .pac (mesma tabela de 16 bytes do PacExtractor). */
    static List<Segment> segments(byte[] pac) throws IOException {
        List<Segment> out = new ArrayList<Segment>();
        if (pac == null || pac.length < 2) return out;
        int count = (pac[0] & 0xFF) | ((pac[1] & 0xFF) << 8);
        if ((count << 4) + 2 > pac.length) {
            throw new IOException("tabela do pac maior que o arquivo (" + count + " segmentos)");
        }
        int base = (count << 4) + 2;
        for (int i = 0; i < count; i++) {
            int p = (i << 4) + 2;
            int off = (pac[p] & 0xFF) | ((pac[p + 1] & 0xFF) << 8)
                    | ((pac[p + 2] & 0xFF) << 16) | ((pac[p + 3] & 0xFF) << 24);
            int size = (pac[p + 4] & 0xFF) | ((pac[p + 5] & 0xFF) << 8)
                    | ((pac[p + 6] & 0xFF) << 16) | ((pac[p + 7] & 0xFF) << 24);
            int type = ((pac[p + 8] & 0xFF) << 24) | ((pac[p + 9] & 0xFF) << 16)
                    | ((pac[p + 10] & 0xFF) << 8) | (pac[p + 11] & 0xFF);
            if (off < 0 || size < 0 || base + off < 0 || base + off + size > pac.length) {
                throw new IOException("segmento " + i + " fora do arquivo");
            }
            out.add(new Segment(type, Arrays.copyOfRange(pac, base + off, base + off + size)));
        }
        return out;
    }

    static final class Segment {
        final int type;
        final byte[] data;

        Segment(int type, byte[] data) {
            this.type = type;
            this.data = data;
        }

        @Override
        public String toString() {
            return typeName(type) + ":" + data.length + " bytes";
        }
    }

    // ------------------------------------------------------------------ arquivos

    private static void copyTree(File src, File dst) throws IOException {
        if (src.isDirectory()) {
            if (!dst.exists() && !dst.mkdirs()) throw new IOException("nao criei " + dst);
            File[] files = src.listFiles();
            if (files == null) return;
            for (File f : files) copyTree(f, new File(dst, f.getName()));
        } else {
            File parent = dst.getParentFile();
            if (parent != null && !parent.exists() && !parent.mkdirs()) throw new IOException("nao criei " + parent);
            copyFile(src, dst);
        }
    }

    private static void copyFile(File src, File dst) throws IOException {
        InputStream in = new FileInputStream(src);
        try {
            FileOutputStream out = new FileOutputStream(dst);
            try {
                byte[] buf = new byte[64 * 1024];
                int r;
                while ((r = in.read(buf)) != -1) out.write(buf, 0, r);
            } finally {
                out.close();
            }
        } finally {
            in.close();
        }
    }

    private static void deleteTree(File f) {
        if (f == null || !f.exists()) return;
        if (f.isDirectory()) {
            File[] files = f.listFiles();
            if (files != null) {
                for (File c : files) deleteTree(c);
            }
        }
        //noinspection ResultOfMethodCallIgnored
        f.delete();
    }

    private static int countFiles(File dir) {
        File[] files = dir.listFiles();
        if (files == null) return 0;
        int n = 0;
        for (File f : files) n += f.isDirectory() ? countFiles(f) : 1;
        return n;
    }

    static byte[] read(File f) throws IOException {
        InputStream in = new FileInputStream(f);
        try {
            ByteArrayOutputStream out = new ByteArrayOutputStream((int) Math.max(16, f.length()));
            byte[] buf = new byte[64 * 1024];
            int r;
            while ((r = in.read(buf)) != -1) out.write(buf, 0, r);
            return out.toByteArray();
        } finally {
            in.close();
        }
    }

    private static void write(File f, byte[] data) throws IOException {
        File parent = f.getAbsoluteFile().getParentFile();
        if (parent != null && !parent.exists() && !parent.mkdirs()) throw new IOException("nao criei " + parent);
        FileOutputStream out = new FileOutputStream(f);
        try {
            out.write(data);
        } finally {
            out.close();
        }
    }
}
