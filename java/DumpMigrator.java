package com.zue.gd.util;

import com.gdgohan.tapbattle.apk.LogUtil;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;

/**
 * Migra dumps (.dac.txt / .bin.txt / .cnv.txt e os .bin.txt dentro de pastas .spr)
 * do formato ANTIGO para o formato NOVO, com backup.
 *
 * Como funciona (sem converter texto→texto na mão):
 *   texto antigo --(builders antigos, pacote legacy)--> binário
 *   binário      --(extratores novos)------------------> texto novo
 * Assim o resultado é exatamente o que o extrator novo geraria do mesmo binário
 * (inclui $SYNC, velocidades em pixels, $MPTS:{ }, HDATs detalhados, etc. e mantém
 * o $TIME/$SE expandidos).
 *
 * Identificação do formato: pasta de pack COM o arquivo ".dumpfmt" = já está no formato
 * novo. Sem o arquivo = formato antigo → migra. O PacExtractor novo grava o ".dumpfmt".
 * Dump novo vindo de outra ferramenta? Crie um arquivo ".dumpfmt" vazio na pasta do
 * pack e ele nunca será convertido.
 *
 * Backup: Dump/_backup_formato_antigo/&lt;pack&gt;/ (FORA da pasta do pack, para o jogo
 * não carregar os arquivos do backup). Um arquivo de backup que já existe nunca é
 * sobrescrito — o backup é sempre o original de verdade.
 */
public final class DumpMigrator {

    public static final String MARKER = ".dumpfmt";
    public static final String CURRENT = "2";
    public static final String BACKUP_DIR = "_backup_formato_antigo";

    private DumpMigrator() {}

    public static final class Result {
        public int converted;
        public int failed;
        public int divergent;
        public final List<String> messages = new ArrayList<String>();

        @Override public String toString() {
            return converted + " convertido(s), " + failed + " falha(s), " + divergent + " divergente(s)";
        }
    }

    public static boolean isCurrent(File packFolder) {
        return new File(packFolder, MARKER).isFile();
    }

    public static void markCurrent(File packFolder) {
        try {
            FileOutputStream o = new FileOutputStream(new File(packFolder, MARKER));
            try {
                o.write(CURRENT.getBytes("UTF-8"));
            } finally {
                o.close();
            }
        } catch (Throwable ignored) {
        }
    }

    /**
     * Migra a pasta do pack se ela ainda estiver no formato antigo. Nunca lança exceção.
     * @return null se não havia nada a fazer.
     */
    public static Result migrateIfNeeded(File packFolder, String pacName) {
        try {
            if (packFolder == null || !packFolder.isDirectory()) return null;
            if (HelpFolder.isHelp(packFolder) || BACKUP_DIR.equals(packFolder.getName())) return null;
            if (isCurrent(packFolder)) return null;

            String pac = pacName == null ? packFolder.getName() : pacName;
            if (pac.toLowerCase().endsWith(".pac")) pac = pac.substring(0, pac.length() - 4);

            File backupRoot = new File(new File(packFolder.getParentFile(), BACKUP_DIR), pac);
            Result r = new Result();
            migrateDir(packFolder, packFolder, pac, backupRoot, r);

            // só marca como novo se nada falhou; com falha, tenta de novo na próxima vez
            if (r.failed == 0) markCurrent(packFolder);
            if (r.converted > 0 || r.failed > 0) {
                log("[DumpMigrator] " + pac + ": " + r + "  (backup: " + backupRoot.getAbsolutePath() + ")");
                writeReport(backupRoot, pac, r);
            }
            return r;
        } catch (Throwable t) {
            log("[DumpMigrator] erro inesperado: " + t);
            return null;
        }
    }

    // ------------------------------------------------------------------

    private static void migrateDir(File dir, File packRoot, String pac, File backupRoot, Result r) {
        File[] files = dir.listFiles();
        if (files == null) return;
        Arrays.sort(files, new Comparator<File>() {
            @Override public int compare(File a, File b) {
                return a.getName().compareTo(b.getName());
            }
        });

        // nome do "pack" que o PacBuilder usa nesta pasta (nome da própria pasta, minúsculo)
        String folderPack = dir.getName().toLowerCase();

        for (File f : files) {
            String lower = f.getName().toLowerCase();
            try {
                if (f.isDirectory()) {
                    if (lower.endsWith(".spr")) {
                        migrateSpr(f, packRoot, backupRoot, r);
                    } else if (!HelpFolder.isHelp(f) && !BACKUP_DIR.equals(f.getName())
                            && !isCurrent(f)) {
                        migrateDir(f, packRoot, pac, backupRoot, r);   // subformas (sub/)
                    }
                    continue;
                }
                if (!f.isFile()) continue;

                if (lower.endsWith(".dac.txt") || lower.endsWith(".bin.txt") || lower.endsWith(".cnv.txt")) {
                    migrateText(f, dir, packRoot, pac, folderPack, backupRoot, r);
                }
            } catch (Throwable t) {
                r.failed++;
                r.messages.add(f.getName() + ": " + t);
                log("[DumpMigrator] falhou " + f.getAbsolutePath() + ": " + t);
            }
        }
    }

    private static void migrateText(File f, File dir, File packRoot, String pac, String folderPack,
                                    File backupRoot, Result r) throws Exception {
        String name = f.getName();
        String lower = name.toLowerCase();
        String base = name.substring(0, name.length() - ".xxx.txt".length());   // ex.: "000"
        String text = new String(readAll(f), "UTF-8");
        String pacFile = pac + ".pac";

        byte[] legacyBin;
        int segKind;          // 0=bin/gamedata, 1=text00, 2=dac, 3=cnv
        int cnvType = 2;

        if (lower.endsWith(".dac.txt")) {
            if ("gamedata".equals(folderPack)) {
                legacyBin = com.zue.gd.util.legacy.BinBuilder.build(text);
                segKind = 0; cnvType = 3;
            } else if ("text00".equals(folderPack)) {
                legacyBin = com.zue.gd.util.legacy.Text00Builder.build(text);
                segKind = 1; cnvType = 3;
            } else {
                if (looksLikeNewDac(text)) { markSkipped(r, name, "já parece estar no formato novo"); return; }
                legacyBin = buildLegacyDac(text);
                segKind = 2;
            }
        } else if (lower.endsWith(".bin.txt")) {
            legacyBin = com.zue.gd.util.legacy.BinBuilder.build(text);
            segKind = 0;
            if ("gamedata".equals(pac.toLowerCase()) || "text00".equals(pac.toLowerCase())) cnvType = 3;
        } else {
            legacyBin = com.zue.gd.util.legacy.CnvBuilder.build(folderPackForCnv(folderPack, pac), text);
            segKind = 3;
        }

        // 1) extrai para uma pasta temporária (se falhar, o arquivo original fica intacto)
        File tmp = new File(dir, ".migrar_tmp");
        deleteTree(tmp);
        tmp.mkdirs();
        try {
            switch (segKind) {
                case 0: BinExtractor.process(pacFile, base, legacyBin, 0, legacyBin.length, cnvType, tmp); break;
                case 1: Text00Extractor.process(pacFile, base, legacyBin, 0, legacyBin.length, tmp); break;
                case 2: DacExtractor.legacyExpanded = true; try { DacExtractor.process(pacFile, base, legacyBin, 0, legacyBin.length, cnvType, tmp); } finally { DacExtractor.legacyExpanded = false; } break;
                default: CnvExtractor.process(pacFile, base, legacyBin, 0, legacyBin.length, cnvType, tmp); break;
            }

            File produced = new File(tmp, name);
            if (!produced.isFile()) {
                // o extrator pode nomear diferente (ex.: .bin.txt de gamedata vira .dac.txt)
                File[] outs = tmp.listFiles();
                if (outs != null && outs.length == 1 && outs[0].isFile()) produced = outs[0];
                else throw new IOException("extrator não gerou " + name);
            }
            byte[] newText = readAll(produced);

            // 2) backup (do original de verdade; nunca sobrescreve backup existente)
            backupFile(f, packRoot, backupRoot);
            backupCompiledSiblings(f, packRoot, backupRoot);

            // 3) substitui
            File target = new File(dir, produced.getName());
            writeAll(target, newText);
            if (!target.getName().equals(name)) f.delete();

            // 4) confere: o builder NOVO precisa devolver o mesmo binário que o antigo
            String warn = verify(segKind, folderPack, target.getName(), newText, legacyBin);
            r.converted++;
            if (warn != null) {
                r.divergent++;
                r.messages.add(name + ": " + warn);
                log("[DumpMigrator] " + name + ": " + warn);
            }
        } finally {
            deleteTree(tmp);
        }
    }

    private static String folderPackForCnv(String folderPack, String pac) {
        return folderPack;   // o PacBuilder novo/antigo usa o nome da pasta
    }

    private static byte[] buildLegacyDac(String text) throws Exception {
        byte[] bytes = text.getBytes("UTF-8");
        java.util.regex.Matcher m = java.util.regex.Pattern.compile("\\$ANO_\\s*(\\d+)").matcher(text);
        int max = -1;
        while (m.find()) max = Math.max(max, Integer.parseInt(m.group(1)));
        int anoCount = max < 0 ? 0 : max + 1;
        if (anoCount <= 0) throw new Exception("DAC sem $ANO_");
        return new com.zue.gd.util.legacy.DacParser(new java.io.ByteArrayInputStream(bytes), anoCount)
                .parse().build();
    }

    /** Marcas que só existem no formato novo do .dac.txt. */
    private static boolean looksLikeNewDac(String t) {
        return t.contains("$SYNC{") || t.contains("$MPTS:{ }") || t.contains("$SYNC {");
    }

    /** @return null se igual; senão descrição da divergência. */
    private static String verify(int segKind, String folderPack, String fileName, byte[] newText, byte[] legacyBin) {
        try {
            byte[] rebuilt;
            File tmp = File.createTempFile("mig", ".txt");
            try {
                writeAll(tmp, newText);
                switch (segKind) {
                    case 0: case 1: rebuilt = BinBuilder.build(tmp); break;
                    case 2: rebuilt = PacBuilder.buildDacBinary(newText); break;
                    default: rebuilt = CnvBuilder.build(folderPack, tmp); break;
                }
            } finally {
                tmp.delete();
            }
            if (!Arrays.equals(rebuilt, legacyBin)) {
                return "o binário compilado pelo formato novo DIFERE do antigo (" + legacyBin.length
                        + " → " + rebuilt.length + " bytes). Confira este arquivo; o original está no backup";
            }
            return null;
        } catch (Throwable t) {
            return "não deu para conferir o round-trip: " + t;
        }
    }

    // ------------------------------------------------------------------ SPR

    private static void migrateSpr(File sprDir, File packRoot, File backupRoot, Result r) {
        File[] files = sprDir.listFiles();
        if (files == null) return;
        Arrays.sort(files, new Comparator<File>() {
            @Override public int compare(File a, File b) {
                return a.getName().compareTo(b.getName());
            }
        });

        List<File> pngs = new ArrayList<File>();
        List<File> bins = new ArrayList<File>();
        for (File f : files) {
            String l = f.getName().toLowerCase();
            if (f.isFile() && l.endsWith(".png")) pngs.add(f);
            else if (f.isFile() && l.endsWith(".bin.txt")) bins.add(f);
        }
        if (bins.isEmpty()) return;

        for (File bin : bins) {
            File tmp = new File(sprDir, ".migrar_tmp");
            try {
                deleteTree(tmp);
                tmp.mkdirs();
                // $IMG:n = n-ésimo PNG em ordem de nome → copia como 000.png, 001.png...
                for (int i = 0; i < pngs.size(); i++) {
                    writeAll(new File(tmp, String.format("%03d.png", i)), readAll(pngs.get(i)));
                }
                byte[] legacyBin = com.zue.gd.util.legacy.SprBuilder.buildBinFromText(bin);
                byte[] newText = SprExtractor.sprBinExtractor(legacyBin, tmp);

                backupFile(bin, packRoot, backupRoot);
                writeAll(bin, newText);
                r.converted++;
            } catch (Throwable t) {
                r.failed++;
                r.messages.add(sprDir.getName() + "/" + bin.getName() + ": " + t);
                log("[DumpMigrator] falhou spr " + bin.getAbsolutePath() + ": " + t);
            } finally {
                deleteTree(tmp);
            }
        }
    }

    // ------------------------------------------------------------------ backup / util

    private static void backupFile(File f, File packRoot, File backupRoot) throws IOException {
        File dst = new File(backupRoot, relative(packRoot, f));
        if (dst.exists()) return;           // nunca sobrescreve o backup original
        dst.getParentFile().mkdirs();
        writeAll(dst, readAll(f));
    }

    private static void backupCompiledSiblings(File txt, File packRoot, File backupRoot) throws IOException {
        String n = txt.getName();
        String compiled = n.substring(0, n.length() - 4);   // tira ".txt"
        File c = new File(txt.getParentFile(), compiled);
        if (c.isFile()) backupFile(c, packRoot, backupRoot);
    }

    private static String relative(File root, File f) {
        String a = root.getAbsolutePath(), b = f.getAbsolutePath();
        String rel = b.startsWith(a) ? b.substring(a.length()) : f.getName();
        while (rel.startsWith("/") || rel.startsWith("\\")) rel = rel.substring(1);
        return rel;
    }

    private static void markSkipped(Result r, String name, String why) {
        r.messages.add(name + ": ignorado (" + why + ")");
    }

    private static void writeReport(File backupRoot, String pac, Result r) {
        try {
            backupRoot.mkdirs();
            StringBuilder sb = new StringBuilder();
            sb.append("Migração do dump '").append(pac).append("' para o formato novo\n");
            sb.append(r).append("\n\n");
            for (String m : r.messages) sb.append(m).append('\n');
            writeAll(new File(backupRoot, "_relatorio_migracao.txt"), sb.toString().getBytes("UTF-8"));
        } catch (Throwable ignored) {
        }
    }

    private static void log(String s) {
        try {
            LogUtil.log(s);
        } catch (Throwable ignored) {
        }
    }

    private static byte[] readAll(File f) throws IOException {
        InputStream in = new FileInputStream(f);
        try {
            ByteArrayOutputStream out = new ByteArrayOutputStream((int) Math.max(16, f.length()));
            byte[] buf = new byte[64 * 1024];
            int n;
            while ((n = in.read(buf)) != -1) out.write(buf, 0, n);
            return out.toByteArray();
        } finally {
            in.close();
        }
    }

    private static void writeAll(File f, byte[] data) throws IOException {
        FileOutputStream o = new FileOutputStream(f);
        try {
            o.write(data);
        } finally {
            o.close();
        }
    }

    private static void deleteTree(File f) {
        if (f == null || !f.exists()) return;
        File[] kids = f.listFiles();
        if (kids != null) for (File k : kids) deleteTree(k);
        f.delete();
    }
}
