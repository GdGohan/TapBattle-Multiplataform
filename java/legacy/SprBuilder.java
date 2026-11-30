package com.zue.gd.util.legacy;

import com.gdgohan.tapbattle.apk.Utility;

import java.io.*;
import java.util.*;
import java.util.regex.*;

public final class SprBuilder {

    private static final int IO_BUFFER = 2 * 1024 * 1024;

    // Patterns compilados uma vez
    private static final Pattern COUNT_P   = Pattern.compile("\\$COUNT:\\s*(\\d+)");
    private static final Pattern PSZ_P     = Pattern.compile("\\$PSZ:\\s*(\\d+)");
    private static final Pattern PCO_P     = Pattern.compile("\\$PCO:\\s*(\\d+)");
    private static final Pattern SSZ_P     = Pattern.compile("\\$SSZ:\\s*(\\d+)");
    private static final Pattern SCO_P     = Pattern.compile("\\$SCO:\\s*(\\d+)");
    private static final Pattern FCO_P     = Pattern.compile("\\$FCO:\\s*(\\d+)");
    private static final Pattern LP_P      = Pattern.compile("\\$LP:\\s*(\\d+)");
    private static final Pattern TP_P      = Pattern.compile("\\$TP:\\s*(\\d+)");
    private static final Pattern IMG_P     = Pattern.compile("\\$IMG\\s*:\\s*(-?\\d+)");
    private static final Pattern VT_P      = Pattern.compile("\\$VT\\s*:\\s*\\[([^\\]]+)]");
    private static final Pattern UV_P      = Pattern.compile("\\$UV\\s*:\\s*\\[([^\\]]+)]");
    private static final Pattern A_P       = Pattern.compile("\\$A\\s*:\\s*(\\d+)");
    private static final Pattern M_P       = Pattern.compile("\\$M\\s*:\\s*(\\d+)");

    private SprBuilder() {}

    public static void build(File sprDir) throws Exception {
        if (sprDir == null || !sprDir.isDirectory()) return;

        File[] files = sprDir.listFiles(new FilenameFilter() {
            @Override public boolean accept(File dir, String name) {
                return name.toLowerCase().endsWith(".bin.txt");
            }
        });

        if (files == null || files.length == 0) return;

        Arrays.sort(files, new Comparator<File>() {
            @Override public int compare(File a, File b) {
                return a.getName().compareTo(b.getName());
            }
        });

        for (File txt : files) {
            byte[] bin = buildBinFromText(txt);
            File out = new File(sprDir, stripTxt(txt.getName()));
            writeFile(out, bin);
        }
    }

    // ================= BIN BUILDER =================
    
    public static byte[] buildBinFromText(File txtFile) throws Exception {
        return buildBinFromText(new FileInputStream(txtFile));
    }
    
    public static byte[] buildBinFromText(InputStream in) throws Exception {
        BufferedReader br = new BufferedReader(
                new InputStreamReader(in, "UTF-8"),
                IO_BUFFER
        );

        ByteArrayOutputStream moviesData = new ByteArrayOutputStream();
        List<Integer> offsets = new ArrayList<Integer>();
        List<Integer> sizes   = new ArrayList<Integer>();

        int movieCount = 0;
        int currentPsz = 0;
        ByteArrayOutputStream current = null;

        String line;
        while ((line = br.readLine()) != null) {
            line = line.trim();
            if (line.isEmpty()) continue;

            if (line.contains("$COUNT:")) {
                movieCount = extractInt(line, COUNT_P);
                continue;
            }

            if (line.contains("$INFO:")) {
                if (current != null) finalizeMovie(current, moviesData, sizes);

                offsets.add(moviesData.size());
                current = new ByteArrayOutputStream();

                currentPsz = extractInt(line, PSZ_P);

                writeShortLE(current, currentPsz);
                writeShortLE(current, extractInt(line, PCO_P));
                writeShortLE(current, extractInt(line, SSZ_P));
                writeShortLE(current, extractInt(line, SCO_P));
                writeShortLE(current, extractInt(line, FCO_P));
                writeShortLE(current, extractInt(line, LP_P));
                writeIntLE(current,  extractInt(line, TP_P));
                continue;
            }

            if (line.contains("$OBJ_") && current != null) {
                int start = current.size();
                int img = extractInt(line, IMG_P);
                writeShortLE(current, img);

                if (img != -1) {
                    writeQuad(current, extract(line, VT_P));
                    writeQuad(current, extract(line, UV_P));
                    current.write(extractInt(line, A_P) & 0xFF);
                    current.write(extractInt(line, M_P) & 0xFF);
                }

                while (current.size() - start < currentPsz) {
                    current.write(0);
                }
            }
        }

        if (current != null) finalizeMovie(current, moviesData, sizes);
        br.close();

        return finalizeBin(movieCount, offsets, sizes, moviesData);
    }

    // ================= HELPERS =================

    private static void writeQuad(ByteArrayOutputStream out, String data) throws IOException {
        String[] v = data.split(",");
        if (v.length == 4) {
            int x = i(v[0]), y = i(v[1]), w = i(v[2]), h = i(v[3]);
            writeShortLE(out, x); writeShortLE(out, y);
            writeShortLE(out, x); writeShortLE(out, y + h);
            writeShortLE(out, x + w); writeShortLE(out, y + h);
            writeShortLE(out, x + w); writeShortLE(out, y);
        } else {
            for (String s : v) writeShortLE(out, i(s));
        }
    }

    private static int i(String s) { return Integer.parseInt(s.trim()); }

    private static void finalizeMovie(ByteArrayOutputStream m, ByteArrayOutputStream all, List<Integer> sizes)
            throws IOException {
        byte[] d = m.toByteArray();
        sizes.add(d.length);
        all.write(d);
    }

    private static byte[] finalizeBin(int count, List<Integer> offs, List<Integer> szs,
                                      ByteArrayOutputStream data) throws IOException {
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        writeShortLE(out, count);
        for (int i = 0; i < count; i++) {
            writeIntLE(out, offs.get(i));
            writeIntLE(out, szs.get(i));
        }
        out.write(data.toByteArray());
        return out.toByteArray();
    }

    private static int extractInt(String src, Pattern p) {
        Matcher m = p.matcher(src);
        return m.find() ? Integer.parseInt(m.group(1)) : 0;
    }

    private static String extract(String src, Pattern p) {
        Matcher m = p.matcher(src);
        return m.find() ? m.group(1) : "";
    }

    private static String stripTxt(String name) {
        int i = name.lastIndexOf(".txt");
        return i > 0 ? name.substring(0, i) : name;
    }

    private static void writeFile(File f, byte[] data) throws IOException {
        FileOutputStream out = new FileOutputStream(f);
        try { out.write(data); } finally { out.close(); }
    }

    private static void writeShortLE(OutputStream os, int v) throws IOException {
        os.write(v & 0xFF); os.write((v >>> 8) & 0xFF);
    }

    private static void writeIntLE(OutputStream os, int v) throws IOException {
        os.write(v & 0xFF);
        os.write((v >>> 8) & 0xFF);
        os.write((v >>> 16) & 0xFF);
        os.write((v >>> 24) & 0xFF);
    }
}