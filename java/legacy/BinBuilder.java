package com.zue.gd.util.legacy;

import com.gdgohan.tapbattle.apk.Utility;

import java.io.*;
import java.nio.charset.Charset;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public final class BinBuilder {

    private static final int IO_BUFFER = 2 * 1024 * 1024;
    private static final Charset UTF8 = Charset.forName("UTF-8");

    private static final Pattern COUNT_PATTERN =
            Pattern.compile("\\$COUNT:\\s*(\\d+)");

    private static final Pattern COL_PATTERN =
            Pattern.compile("\\$COL:\\s*(\\d+)");
    private static final Pattern ROW_PATTERN =
            Pattern.compile("\\$ROW:\\s*(\\d+)");

    private static final Pattern TXT_PATTERN =
            Pattern.compile("\\$T_\\d+:\\s*\"(.*?)\",", Pattern.DOTALL);

    private static final Pattern RAW_PATTERN =
            Pattern.compile("&([0-9A-Fa-f]{2})");

    private static final Pattern SOUND_PATTERN =
            Pattern.compile("\\$id:\\s*(-?\\d+),\\s*\\$loop:\\s*(\\d+)");

    private static final Pattern INIT_CHAR_PATTERN =
            Pattern.compile(
                    "\\$level:(\\d+),\\s*\\$exp:(\\d+),\\s*" +
                    "\\$card1:(\\d+),\\s*\\$card2:(\\d+),\\s*" +
                    "\\$card3:(\\d+),\\s*\\$card4:(\\d+),\\s*" +
                    "\\$card5:(\\d+),\\s*\\$card6:(\\d+),\\s*" +
                    "\\$card7:(\\d+),\\s*\\$card8:(\\d+)"
            );

    private static final Pattern SIMPLE_BYTE_PATTERN =
            Pattern.compile("(?:\\$LVL_\\d+|\\$index|\\$isDef):\\s*(\\d+)");

    private static final Pattern BACKGROUND_PATTERN =
            Pattern.compile("\\$DEF_BACKGROUND:(\\d+)");

    private BinBuilder() {}
    
    public static byte[] build(File txtFile) throws Exception {
        String content = readFastText(txtFile);
        return build(content);
    }

    public static byte[] build(String content) throws Exception {
        Matcher mCount = COUNT_PATTERN.matcher(content);
        if (!mCount.find()) {
            throw new Exception("Tag $COUNT não encontrada.");
        }
        int count = Integer.parseInt(mCount.group(1));

        ByteArrayOutputStream header =
                new ByteArrayOutputStream(count * 8);
        ByteArrayOutputStream body =
                new ByteArrayOutputStream(content.length() / 2);

        int dataOffset = 2 + (count * 8);

        for (int i = 0; i < count; i++) {
            String block = getBalancedBlock(content, "$HDAT_" + i + ":");

            int col = 0;
            int row = 0;
            byte[] data = new byte[0];

            if (block != null) {
                col = extractInt(block, COL_PATTERN);
                row = extractInt(block, ROW_PATTERN);
                data = buildInnerBlock(block);
            }

            writeIntLE(header, dataOffset);
            writeShortLE(header, col);
            writeShortLE(header, row);

            body.write(data);
            dataOffset += data.length;
        }

        ByteArrayOutputStream out =
                new ByteArrayOutputStream(2 + header.size() + body.size());

        writeShortLE(out, count);
        out.write(header.toByteArray());
        out.write(body.toByteArray());

        return out.toByteArray();
    }

    private static byte[] buildInnerBlock(String block) throws IOException {
        ByteArrayOutputStream out =
                new ByteArrayOutputStream(block.length());

        if (block.contains("$TXT:")) {
            Matcher m = TXT_PATTERN.matcher(block);
            while (m.find()) {
                byte[] b = unescape(m.group(1)).getBytes("UTF-8");
                writeShortBE(out, b.length);
                out.write(b);
            }
        }
        else if (block.contains("$RAW:B[")) {
            int s = block.indexOf('[');
            int e = block.lastIndexOf(']');
            if (s != -1 && e > s) {
                Matcher m = RAW_PATTERN.matcher(block.substring(s, e));
                while (m.find()) {
                    out.write(Integer.parseInt(m.group(1), 16));
                }
            }
        }
        else if (block.contains("$SOUND")) {
            Matcher m = SOUND_PATTERN.matcher(block);
            while (m.find()) {
                out.write((Integer.parseInt(m.group(1)) + 1) & 0xFF);
                out.write(Integer.parseInt(m.group(2)) != 0 ? 1 : 0);
            }
        }
        else if (block.contains("$INIT_CHAR_VALUES")) {
            Matcher m = INIT_CHAR_PATTERN.matcher(block);
            while (m.find()) {
                for (int i = 1; i <= 10; i++) {
                    out.write(Integer.parseInt(m.group(i)) & 0xFF);
                }
            }
        }
        else if (block.contains("$EXP_NEXT_LEVEL") || block.contains("$DEF_CHARS")) {
            Matcher m = SIMPLE_BYTE_PATTERN.matcher(block);
            while (m.find()) {
                out.write(Integer.parseInt(m.group(1)) & 0xFF);
            }
        }
        else if (block.contains("$DEF_BACKGROUND")) {
            Matcher m = BACKGROUND_PATTERN.matcher(block);
            if (m.find()) {
                out.write(Integer.parseInt(m.group(1)) & 0xFF);
            }
        }

        return out.toByteArray();
    }

    private static int extractInt(String src, Pattern p) {
        Matcher m = p.matcher(src);
        return m.find() ? Integer.parseInt(m.group(1)) : 0;
    }

    private static String unescape(String s) {
        StringBuilder sb = new StringBuilder(s.length());
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == '\\' && i + 1 < s.length()) {
                char n = s.charAt(i + 1);
                if (n == 'n') { sb.append('\n'); i++; continue; }
                if (n == 'r') { sb.append('\r'); i++; continue; }
                if (n == '"') { sb.append('"');  i++; continue; }
                if (n == '\\') { sb.append('\\'); i++; continue; }
            }
            sb.append(c);
        }
        return sb.toString();
    }

    private static String getBalancedBlock(String text, String key) {
        int start = text.indexOf(key);
        if (start < 0) return null;

        int brace = text.indexOf('{', start);
        if (brace < 0) return null;

        int depth = 0;
        for (int i = brace; i < text.length(); i++) {
            char c = text.charAt(i);
            if (c == '{') depth++;
            else if (c == '}' && --depth == 0) {
                return text.substring(start, i + 1);
            }
        }
        return null;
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

    private static void writeShortLE(OutputStream os, int v) throws IOException {
        os.write(v & 0xFF);
        os.write((v >>> 8) & 0xFF);
    }

    private static void writeShortBE(OutputStream os, int v) throws IOException {
        os.write((v >>> 8) & 0xFF);
        os.write(v & 0xFF);
    }

    private static void writeIntLE(OutputStream os, int v) throws IOException {
        os.write(v & 0xFF);
        os.write((v >>> 8) & 0xFF);
        os.write((v >>> 16) & 0xFF);
        os.write((v >>> 24) & 0xFF);
    }
}