package com.zue.gd.util;

import java.io.*;
import java.nio.charset.StandardCharsets;

public final class ActExtractor {

    private ActExtractor() {}

    // =========================================================
    // API pública (padrão dos seus extractors)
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

        File base = new File(outDir, index + ".act");

        //saveRaw(data, new File(base.getAbsolutePath() + ".bin"));
        dumpLogic(data, new File(base.getAbsolutePath() + ".txt"));
        dumpHex(data, new File(base.getAbsolutePath() + ".hex.txt"));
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
    // Dump lógico (LEGÍVEL)
    // =========================================================
    private static void dumpLogic(byte[] data, File out) throws IOException {

        try (PrintWriter w = new PrintWriter(
                new OutputStreamWriter(
                        new FileOutputStream(out),
                        StandardCharsets.UTF_8))) {

            w.println("ACT_DUMP");
            w.println("size = " + data.length);
            w.println();

            int countU16 = data.length / 2;
            w.println("---- U16 VIEW ----");

            for (int i = 0; i < countU16; i++) {
                int off = i * 2;
                int v =
                        (data[off] & 0xFF) |
                        ((data[off + 1] & 0xFF) << 8);

                w.printf("[%04X] u16 = %5d (0x%04X)%n", off, v, v);
            }

            if (data.length >= 4) {
                w.println();
                w.println("---- U32 VIEW ----");

                int countU32 = data.length / 4;
                for (int i = 0; i < countU32; i++) {
                    int off = i * 4;
                    int v =
                            (data[off] & 0xFF) |
                            ((data[off + 1] & 0xFF) << 8) |
                            ((data[off + 2] & 0xFF) << 16) |
                            ((data[off + 3] & 0xFF) << 24);

                    w.printf("[%04X] u32 = %10d (0x%08X)%n", off, v, v);
                }
            }
        }
    }

    // =========================================================
    // Hex dump (debug)
    // =========================================================
    private static void dumpHex(byte[] data, File out) throws IOException {

        try (PrintWriter w = new PrintWriter(
                new OutputStreamWriter(
                        new FileOutputStream(out),
                        StandardCharsets.UTF_8))) {

            int cols = 16;

            for (int i = 0; i < data.length; i += cols) {
                w.printf("%04X: ", i);

                for (int j = 0; j < cols; j++) {
                    if (i + j < data.length) {
                        w.printf("%02X ", data[i + j] & 0xFF);
                    } else {
                        w.print("   ");
                    }
                }

                w.print(" | ");

                for (int j = 0; j < cols && i + j < data.length; j++) {
                    int c = data[i + j] & 0xFF;
                    w.print((c >= 32 && c <= 126) ? (char) c : '.');
                }

                w.println();
            }
        }
    }
}