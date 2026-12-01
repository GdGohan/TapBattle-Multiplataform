package com.zue.gd.util.legacy;

import com.gdgohan.tapbattle.apk.Utility;

import java.io.*;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public final class CnvBuilder {

    private static final int IO_BUFFER = 2 * 1024 * 1024; // 2 MB

    // Compila UMA vez
    private static final Pattern CNV_PATTERN = Pattern.compile(
            "\\$src:(-?\\d+),\\s*\\$x:(-?\\d+),\\s*\\$y:(-?\\d+),\\s*\\$w:(-?\\d+),\\s*\\$h:(-?\\d+)"
    );

    private CnvBuilder() {}
    
    public static byte[] build(String packName, File cnvFile) throws Exception {
        String content = readFastText(cnvFile);
        return build(packName, content);
    }

    public static byte[] build(String packName, String content) throws Exception {
        boolean isChar = packName.matches("char\\d{2}");
        
        Matcher m = CNV_PATTERN.matcher(content);

        // 9 bytes por registro → evita realocação
        ByteArrayOutputStream out =
                new ByteArrayOutputStream(content.length() / 10);

        while (m.find()) {
            int src = Integer.parseInt(m.group(1));
            int x   = Integer.parseInt(m.group(2));
            int y   = Integer.parseInt(m.group(3));
            int w   = Integer.parseInt(m.group(4));
            int h   = Integer.parseInt(m.group(5));

            if (isChar) {
                x >>= 1;
                y >>= 1;
                w >>= 1;
                h >>= 1;
            }

            out.write(src & 0xFF);
            writeShortBE(out, x);
            writeShortBE(out, y);
            writeShortBE(out, w);
            writeShortBE(out, h);
        }

        return out.toByteArray();
    }

    private static void writeShortBE(OutputStream os, int v) throws IOException {
        os.write((v >>> 8) & 0xFF);
        os.write(v & 0xFF);
    }

    private static String readFastText(File f) throws IOException {
        FileInputStream in = new FileInputStream(f);
        try {
            ByteArrayOutputStream out =
                    new ByteArrayOutputStream((int) f.length());

            byte[] buf = new byte[IO_BUFFER];
            int r;
            while ((r = in.read(buf)) != -1) {
                out.write(buf, 0, r);
            }
            return new String(out.toByteArray(), "UTF-8");
        } finally {
            in.close();
        }
    }
}