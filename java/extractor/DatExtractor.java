package com.zue.gd.util;

import java.io.*;
import java.nio.charset.Charset;
import java.nio.charset.StandardCharsets;

public final class DatExtractor {

    private DatExtractor() {}

    // =========================================================
    // API pública
    // =========================================================
    public static void process(String pacName,
                               String index,
                               byte[] src,
                               int dataPos,
                               int dataSize,
                               File outDir) throws Exception {

        if (!outDir.exists()) outDir.mkdirs();

        byte[] data = new byte[dataSize];
        System.arraycopy(src, dataPos, data, 0, dataSize);

        File base = new File(outDir, index + ".dat");

        //saveRaw(data, new File(base.getAbsolutePath() + ".bin"));
        dumpLogic(data, new File(base.getAbsolutePath() + ".txt"));
        dumpHex(data, new File(base.getAbsolutePath() + ".hex.txt"));
        dumpStrings(data, new File(base.getAbsolutePath() + ".strings.txt"));
    }

    // =========================================================
    // BIN bruto
    // =========================================================
    private static void saveRaw(byte[] data, File out) throws IOException {
        try (FileOutputStream fos = new FileOutputStream(out)) {
            fos.write(data);
        }
    }

    // =========================================================
    // Dump lógico (u16 / u32)
    // =========================================================
    private static void dumpLogic(byte[] data, File out) throws IOException {

        try (PrintWriter w = new PrintWriter(
                new OutputStreamWriter(
                        new FileOutputStream(out),
                        StandardCharsets.UTF_8))) {

            w.println("DAT_DUMP");
            w.println("size = " + data.length);
            w.println();

            w.println("---- U16 ----");
            for (int i = 0; i + 1 < data.length; i += 2) {
                int v =
                        (data[i] & 0xFF) |
                        ((data[i + 1] & 0xFF) << 8);
                w.printf("[%04X] %5d (0x%04X)%n", i, v, v);
            }

            w.println();
            w.println("---- U32 ----");
            for (int i = 0; i + 3 < data.length; i += 4) {
                int v =
                        (data[i] & 0xFF) |
                        ((data[i + 1] & 0xFF) << 8) |
                        ((data[i + 2] & 0xFF) << 16) |
                        ((data[i + 3] & 0xFF) << 24);
                w.printf("[%04X] %10d (0x%08X)%n", i, v, v);
            }
        }
    }

    // =========================================================
    // Strings reais (UTF-16LE + ASCII)
    // =========================================================
    private static void dumpStrings(byte[] data, File out) throws IOException {

        try (PrintWriter w = new PrintWriter(
                new OutputStreamWriter(
                        new FileOutputStream(out),
                        StandardCharsets.UTF_8))) {

            w.println("---- UTF-16LE STRINGS ----");

            for (int i = 0; i + 1 < data.length; i += 2) {
                int len = 0;
                while (i + len + 1 < data.length) {
                    if (data[i + len] == 0 && data[i + len + 1] == 0)
                        break;
                    len += 2;
                }

                if (len >= 6) {
                    String s = new String(data, i, len, Charset.forName("UTF-16LE"));
                    if (isSane(s)) {
                        w.printf("[%04X] %s%n", i, s);
                    }
                }
                i += len;
            }

            w.println();
            w.println("---- ASCII STRINGS ----");

            int start = -1;
            for (int i = 0; i < data.length; i++) {
                int c = data[i] & 0xFF;
                if (c >= 0x20 && c <= 0x7E) {
                    if (start < 0) start = i;
                } else {
                    if (start >= 0 && i - start >= 4) {
                        String s = new String(data, start, i - start, StandardCharsets.US_ASCII);
                        w.printf("[%04X] %s%n", start, s);
                    }
                    start = -1;
                }
            }
        }
    }

    private static boolean isSane(String s) {
        for (char c : s.toCharArray()) {
            if (c < 0x20 && c != '\t')
                return false;
        }
        return true;
    }

    // =========================================================
    // Hex dump
    // =========================================================
    private static void dumpHex(byte[] data, File out) throws IOException {

        try (PrintWriter w = new PrintWriter(
                new OutputStreamWriter(
                        new FileOutputStream(out),
                        StandardCharsets.UTF_8))) {

            for (int i = 0; i < data.length; i += 16) {
                w.printf("%04X: ", i);
                for (int j = 0; j < 16; j++) {
                    if (i + j < data.length)
                        w.printf("%02X ", data[i + j] & 0xFF);
                    else
                        w.print("   ");
                }
                w.print(" | ");
                for (int j = 0; j < 16 && i + j < data.length; j++) {
                    int c = data[i + j] & 0xFF;
                    w.print((c >= 32 && c <= 126) ? (char) c : '.');
                }
                w.println();
            }
        }
    }
}