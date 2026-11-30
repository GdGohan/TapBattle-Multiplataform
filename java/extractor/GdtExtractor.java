package com.zue.gd.util;

import java.io.*;
import java.nio.charset.Charset;
import java.nio.charset.StandardCharsets;

/**
 * Extractor de arquivos GDT (gdt1.00)
 * Dragon Ball Tap Battle
 */
public final class GdtExtractor {

    private GdtExtractor() {}

    // =========================================================
    // API pública (igual aos outros extractors)
    // =========================================================
    public static void process(String pacName,
                               String index,
                               byte[] src,
                               int dataPos,
                               int dataSize,
                               File outDir) throws Exception {

        byte[] data = new byte[dataSize];
        System.arraycopy(src, dataPos, data, 0, dataSize);

        String dump = extractGdtStream(data);

        if (!outDir.exists()) outDir.mkdirs();
        File out = new File(outDir, index + ".gdt.txt");

        try (OutputStreamWriter w =
                     new OutputStreamWriter(
                             new FileOutputStream(out),
                             "UTF-8")) {
            w.write(dump);
        }
    }

    // =========================================================
    // Core
    // =========================================================
    private static String extractGdtStream(byte[] data) {

        StringBuilder out = new StringBuilder();
    
        if (data.length < 8)
            return "INVALID_GDT\n";
    
        String magic = new String(data, 0, 7, Charset.forName("US-ASCII"));
        if (!magic.equals("gdt1.00"))
            return "INVALID_GDT\n";
    
        out.append("GDT_STREAM_ {\n");
    
        int pos = 8;
        int rec = 0;
    
        while (pos < data.length) {
    
            out.append("   $BLK_").append(rec++).append(": ");
    
            // tenta detectar string Shift-JIS
            int strLen = detectSJISString(data, pos);
    
            if (strLen > 0) {
                String s = new String(data, pos, strLen, Charset.forName("Shift_JIS"));
                s = escape(s);
    
                out.append("{ $STR:\"").append(s).append("\" },\n");
                pos += strLen;
                continue;
            }
    
            // senão, dump raw (16 bytes)
            int dump = Math.min(16, data.length - pos);
            out.append("{ $RAW:B[");
    
            for (int i = 0; i < dump; i++) {
                out.append("&")
                   .append(String.format("%02X", data[pos + i] & 0xFF))
                   .append(",");
            }
    
            out.append("] },\n");
            pos += dump;
        }
    
        out.append("}\n");
        return out.toString();
    }

    // =========================================================
    // Utils
    // =========================================================
    private static int readU16LE(byte[] b, int p) {
        return (b[p] & 0xFF) | ((b[p + 1] & 0xFF) << 8);
    }

    private static String decodeSJIS(byte[] data, int pos, int len) {
        try {
            return new String(data, pos, len, Charset.forName("Shift_JIS"));
        } catch (Exception e) {
            return "";
        }
    }
    
    private static int detectSJISString(byte[] data, int pos) {
    
        int p = pos;
        int max = Math.min(data.length, pos + 256);
    
        while (p + 1 < max) {
            int b1 = data[p] & 0xFF;
            int b2 = data[p + 1] & 0xFF;
    
            // ASCII
            if (b1 >= 0x20 && b1 <= 0x7E) {
                p++;
                continue;
            }
    
            // Shift-JIS lead bytes
            if ((b1 >= 0x81 && b1 <= 0x9F) ||
                (b1 >= 0xE0 && b1 <= 0xEF)) {
    
                if (b2 >= 0x40 && b2 <= 0xFC && b2 != 0x7F) {
                    p += 2;
                    continue;
                }
            }
            break;
        }
    
        int len = p - pos;
        return (len >= 4) ? len : 0;
    }

    private static String escape(String s) {
        return s.replace("\\", "\\\\")
                .replace("\"", "\\\"")
                .replace("\n", "\\n")
                .replace("\r", "\\r");
    }
}