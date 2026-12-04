package com.gdgohan.tapbattle.apk;

/**
 * Ponto UNICO de deteccao de formato de midia (imagem / animacao / video).
 * Tudo no jogo que precisa saber "isso e png? gif? mp4?" deve perguntar aqui.
 * Java puro, sem dependencia de Android: funciona em qualquer API.
 *
 * Detecta pelos magic bytes (nao pela extensao), sempre dentro de uma fatia
 * [off, off+len) do array, entao serve tanto para arquivo solto quanto para
 * uma entrada dentro de um pac.
 */
public final class FormatDetector {
    public static final int UNKNOWN = 0;
    public static final int PNG  = 1;
    public static final int APNG = 2;
    public static final int JPEG = 3;
    public static final int GIF  = 4;
    public static final int WEBP = 5;
    public static final int MP4  = 6;
    public static final int WEBM = 7;

    private FormatDetector() {}

    // ---------------------------------------------------------------- detect

    public static int detect(byte[] d) {
        return d == null ? UNKNOWN : detect(d, 0, d.length);
    }

    public static int detect(byte[] d, int off, int len) {
        // sem "off + len": com offset lixo (tabela de pac invalida) a soma estoura o int e passava na checagem (crash no port C)
        if (d == null || off < 0 || len < 4 || len > d.length || off > d.length - len) return UNKNOWN;

        int b0 = d[off] & 0xFF, b1 = d[off + 1] & 0xFF, b2 = d[off + 2] & 0xFF, b3 = d[off + 3] & 0xFF;

        // GIF87a / GIF89a
        if (len >= 6 && b0 == 'G' && b1 == 'I' && b2 == 'F' && b3 == '8'
                && (d[off + 4] == '7' || d[off + 4] == '9') && d[off + 5] == 'a') return GIF;

        // PNG (e APNG, se houver o chunk acTL antes do primeiro IDAT)
        if (len >= 8 && b0 == 0x89 && b1 == 'P' && b2 == 'N' && b3 == 'G'
                && (d[off + 4] & 0xFF) == 0x0D && (d[off + 5] & 0xFF) == 0x0A
                && (d[off + 6] & 0xFF) == 0x1A && (d[off + 7] & 0xFF) == 0x0A) {
            return hasActl(d, off, len) ? APNG : PNG;
        }

        // JPEG
        if (b0 == 0xFF && b1 == 0xD8 && b2 == 0xFF) return JPEG;

        // WebM / Matroska (EBML header)
        if (b0 == 0x1A && b1 == 0x45 && b2 == 0xDF && b3 == 0xA3) return WEBM;

        // WebP: "RIFF"....."WEBP"
        if (len >= 12 && b0 == 'R' && b1 == 'I' && b2 == 'F' && b3 == 'F'
                && d[off + 8] == 'W' && d[off + 9] == 'E' && d[off + 10] == 'B' && d[off + 11] == 'P') return WEBP;

        // MP4 / MOV: caixa ISO-BMFF, tipo nos bytes 4..7
        if (len >= 12) {
            int t0 = d[off + 4], t1 = d[off + 5], t2 = d[off + 6], t3 = d[off + 7];
            if (t0 == 'f' && t1 == 't' && t2 == 'y' && t3 == 'p') return MP4;
            if (t0 == 'm' && t1 == 'o' && t2 == 'o' && t3 == 'v') return MP4;
            if (t0 == 'm' && t1 == 'd' && t2 == 'a' && t3 == 't') return MP4;
            if (t0 == 'w' && t1 == 'i' && t2 == 'd' && t3 == 'e') return MP4;
        }
        return UNKNOWN;
    }

    /** acTL precisa vir antes do primeiro IDAT; entao para no IDAT (nao varre o arquivo todo). */
    private static boolean hasActl(byte[] d, int off, int len) {
        long pos = off + 8L;
        long end = off + (long) len;
        while (pos + 8 <= end) {
            int p = (int) pos;
            long chunkLen = ((d[p] & 0xFFL) << 24) | ((d[p + 1] & 0xFFL) << 16)
                          | ((d[p + 2] & 0xFFL) << 8) | (d[p + 3] & 0xFFL);
            char c1 = (char) (d[p + 4] & 0xFF), c2 = (char) (d[p + 5] & 0xFF),
                 c3 = (char) (d[p + 6] & 0xFF), c4 = (char) (d[p + 7] & 0xFF);
            if (c1 == 'a' && c2 == 'c' && c3 == 'T' && c4 == 'L') return true;
            if (c1 == 'I' && c2 == 'D' && c3 == 'A' && c4 == 'T') return false;
            pos += 12 + chunkLen; // tamanho(4) + tipo(4) + dados + crc(4)
        }
        return false;
    }

    // ------------------------------------------------------------ por "kind"

    public static boolean isVideo(int kind)         { return kind == MP4 || kind == WEBM; }
    public static boolean isStaticImage(int kind)   { return kind == PNG || kind == JPEG || kind == WEBP; }
    public static boolean isAnimatedImage(int kind) { return kind == GIF || kind == APNG; }
    public static boolean isTexture(int kind)       { return kind != UNKNOWN; }

    // --------------------------------------------------- atalhos sobre bytes

    public static boolean isGIF(byte[] d)        { return detect(d) == GIF; }
    public static boolean isAPNG(byte[] d)       { return detect(d) == APNG; }
    public static boolean isVideo(byte[] d)      { return isVideo(detect(d)); }
    public static boolean isTexture(byte[] d)    { return isTexture(detect(d)); }
    public static boolean isTexture(byte[] d, int off, int len) { return isTexture(detect(d, off, len)); }

    // ---------------------------------------------------------------- util

    /** Extensao (com ponto) para gravar arquivo temporario. */
    public static String extension(int kind) {
        switch (kind) {
            case PNG: case APNG: return ".png";
            case JPEG: return ".jpg";
            case GIF:  return ".gif";
            case WEBP: return ".webp";
            case MP4:  return ".mp4";
            case WEBM: return ".webm";
            default:   return ".bin";
        }
    }

    public static String name(int kind) {
        switch (kind) {
            case PNG: return "png";
            case APNG: return "apng";
            case JPEG: return "jpg";
            case GIF: return "gif";
            case WEBP: return "webp";
            case MP4: return "mp4";
            case WEBM: return "webm";
            default: return "";
        }
    }
}
