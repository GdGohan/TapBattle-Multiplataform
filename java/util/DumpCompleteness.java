package com.zue.gd.util;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.io.InputStreamReader;
import java.io.BufferedReader;
import java.io.OutputStreamWriter;
import java.io.BufferedWriter;
import java.util.ArrayList;
import java.util.List;

/**
 * Integridade de uma pasta de Dump (modo Dump do gamedata/text00/etc.).
 *
 * <p>Antes, o Compiler considerava a pasta completa se existisse QUALQUER arquivo
 * (exceto o marcador de formato). Um Dump parcial — por exemplo só {@code 000.cnv},
 * quando a extração parou no primeiro segmento — então nunca era reextraído.
 *
 * <p>Agora a pasta guarda, em {@link #MANIFEST}, a lista exata dos arquivos que o
 * PAC produz. Ela só é completa se todos eles existirem. Quando não é, a extração é
 * refeita numa pasta temporária e apenas os arquivos AUSENTES são copiados; arquivos
 * já existentes (inclusive os editados pelo usuário) nunca são sobrescritos.
 *
 * <p>Sem dependência de Android: é compilada também pelo PacTool.
 */
public final class DumpCompleteness {

    /** Lista de arquivos produzidos pelo PAC, um caminho relativo (com '/') por linha. */
    public static final String MANIFEST = ".dumpfiles";

    /** Marcador de formato gravado pelo DumpMigrator/PacExtractor: nunca é segmento. */
    private static final String FORMAT_MARKER = ".dumpfmt";

    /** Extração do PAC para a pasta temporária já escolhida pelo chamador. */
    public interface Extractor {
        void run() throws Exception;
    }

    private DumpCompleteness() {}

    /**
     * @return true se o manifesto lista arquivos e todos estão presentes; para Dumps
     *         antigos sem manifesto, aceita um marcador de formato atual somente quando
     *         há ao menos um arquivo de dados. Um manifesto existente continua sendo
     *         validado estritamente para permitir recuperar segmentos ausentes.
     */
    public static boolean isComplete(File folder) {
        if (folder == null || !folder.isDirectory()) return false;
        List<String> expected = readManifest(new File(folder, MANIFEST));
        if (expected.isEmpty()) {
            // GodChapter e outros mods podem distribuir Dumps já extraídos com
            // .dumpfmt, mas sem .dumpfiles. Reextrair esses PACs é redundante e
            // ainda pode sobrescrever a intenção de manter o Dump existente.
            // O marcador é escrito após uma extração/migração bem-sucedida; exija
            // dados reais para não tratar uma pasta vazia como completa.
            return DumpMigrator.isCurrent(folder) && hasPayloadFiles(folder);
        }
        for (String rel : expected) {
            if (!new File(folder, rel).isFile()) return false;
        }
        return true;
    }

    private static boolean hasPayloadFiles(File folder) {
        File[] kids = folder.listFiles();
        if (kids == null) return false;
        for (File kid : kids) {
            if (kid.isDirectory()) {
                String name = kid.getName();
                if (name.startsWith("#") || name.startsWith("_")) continue;
                if (hasPayloadFiles(kid)) return true;
            } else if (kid.isFile()
                    && !kid.getName().equalsIgnoreCase(FORMAT_MARKER)
                    && !kid.getName().equalsIgnoreCase(MANIFEST)) {
                return true;
            }
        }
        return false;
    }

    /**
     * Preenche a pasta de Dump com os segmentos ausentes.
     *
     * @param projectFolder pasta do pack (ex.: Dump/gamedata); criada se não existir
     * @param tmpFolder     pasta temporária onde o extrator grava (ex.: Dump.fill/gamedata);
     *                      é apagada ao final, com sucesso ou não
     * @param extractor     extração completa do PAC para {@code tmpFolder}
     * @return os caminhos relativos que o PAC produz (o novo manifesto)
     * @throws Exception se a extração falhar; nesse caso nada da pasta de Dump é alterado
     */
    public static List<String> fillMissing(File projectFolder, File tmpFolder, Extractor extractor)
            throws Exception {
        deleteTree(tmpFolder);
        if (!tmpFolder.mkdirs() && !tmpFolder.isDirectory()) {
            throw new IOException("Não foi possível criar a pasta temporária: " + tmpFolder);
        }
        try {
            extractor.run();

            List<String> produced = new ArrayList<String>();
            collect(tmpFolder, "", produced);
            if (produced.isEmpty()) {
                throw new IOException("A extração não gerou arquivos para " + projectFolder);
            }

            if (!projectFolder.isDirectory() && !projectFolder.mkdirs()) {
                throw new IOException("Não foi possível criar a pasta do Dump: " + projectFolder);
            }
            for (String rel : produced) {
                File target = new File(projectFolder, rel);
                if (target.exists()) continue; // preserva o que já existe (inclusive edições)
                File src = new File(tmpFolder, rel);
                File parent = target.getParentFile();
                if (parent != null && !parent.isDirectory() && !parent.mkdirs()) {
                    throw new IOException("Não foi possível criar: " + parent);
                }
                copy(src, target);
            }

            writeManifest(new File(projectFolder, MANIFEST), produced);
            return produced;
        } finally {
            deleteTree(tmpFolder);
        }
    }

    /** Lista os arquivos de {@code dir} com caminhos relativos, ignorando o marcador. */
    static void collect(File dir, String prefix, List<String> out) {
        File[] kids = dir.listFiles();
        if (kids == null) return;
        for (File kid : kids) {
            String name = kid.getName();
            if (kid.isDirectory()) {
                collect(kid, prefix + name + "/", out);
            } else if (kid.isFile()
                    && !name.equalsIgnoreCase(FORMAT_MARKER)
                    && !name.equalsIgnoreCase(MANIFEST)) {
                out.add(prefix + name);
            }
        }
    }

    static List<String> readManifest(File manifest) {
        List<String> out = new ArrayList<String>();
        if (!manifest.isFile()) return out;
        BufferedReader r = null;
        try {
            r = new BufferedReader(new InputStreamReader(new FileInputStream(manifest), "UTF-8"));
            String line;
            while ((line = r.readLine()) != null) {
                line = line.trim();
                if (line.length() == 0 || line.startsWith("#")) continue;
                if (line.contains("..") || line.startsWith("/")) return new ArrayList<String>();
                out.add(line);
            }
        } catch (IOException e) {
            return new ArrayList<String>();
        } finally {
            closeQuietly(r);
        }
        return out;
    }

    static void writeManifest(File manifest, List<String> names) throws IOException {
        BufferedWriter w = null;
        try {
            w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(manifest), "UTF-8"));
            for (String n : names) {
                w.write(n);
                w.write('\n');
            }
        } finally {
            if (w != null) w.close();
        }
    }

    private static void copy(File src, File dst) throws IOException {
        InputStream in = null;
        OutputStream out = null;
        try {
            in = new FileInputStream(src);
            out = new FileOutputStream(dst);
            byte[] buf = new byte[64 * 1024];
            int n;
            while ((n = in.read(buf)) > 0) out.write(buf, 0, n);
        } finally {
            closeQuietly(in);
            closeQuietly(out);
        }
    }

    static void deleteTree(File f) {
        if (f == null || !f.exists()) return;
        File[] kids = f.listFiles();
        if (kids != null) for (File kid : kids) deleteTree(kid);
        f.delete();
    }

    private static void closeQuietly(java.io.Closeable c) {
        if (c == null) return;
        try {
            c.close();
        } catch (IOException ignored) {
            // leitura/escrita já concluída
        }
    }
}
