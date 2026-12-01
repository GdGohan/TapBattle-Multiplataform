package com.gdgohan.tapbattle.apk;

/**
 * Indexa o canal alpha de um WebM (VP8/VP9 com alpha, o formato que o ffmpeg gera com
 * -pix_fmt yuva420p e que o Chrome le). Java puro, sem dependencia de Android.
 *
 * Como o WebM guarda o alpha: cada frame de cor vem num BlockGroup e o frame de alpha
 * (outro bitstream VP8/VP9, onde o alpha esta no plano Y) vai dentro dele, em
 * BlockAdditions > BlockMore > BlockAdditional, com BlockAddID = 1.
 * O MediaPlayer/MediaCodec do Android ignora esse bloco, por isso a transparencia
 * "some". Aqui so montamos um indice (pts, offset, tamanho) apontando para o array
 * original: nenhum frame e copiado.
 *
 * O varredor e "plano": entra nos elementos mestres que interessam e pula os demais
 * pelo tamanho. Assim funciona tambem com Segment/Cluster de tamanho desconhecido
 * (arquivos gravados em streaming).
 */
final class WebmAlpha {
    static final String MIME_VP8 = "video/x-vnd.on2.vp8";
    static final String MIME_VP9 = "video/x-vnd.on2.vp9";

    // IDs EBML (incluem os bits marcadores do tamanho)
    private static final int ID_EBML          = 0x1A45DFA3;
    private static final int ID_SEGMENT       = 0x18538067;
    private static final int ID_INFO          = 0x1549A966;
    private static final int ID_TIMECODESCALE = 0x2AD7B1;
    private static final int ID_TRACKS        = 0x1654AE6B;
    private static final int ID_TRACKENTRY    = 0xAE;
    private static final int ID_TRACKNUMBER   = 0xD7;
    private static final int ID_TRACKTYPE     = 0x83;
    private static final int ID_CODECID       = 0x86;
    private static final int ID_VIDEO         = 0xE0;
    private static final int ID_PIXELWIDTH    = 0xB0;
    private static final int ID_PIXELHEIGHT   = 0xBA;
    private static final int ID_CLUSTER       = 0x1F43B675;
    private static final int ID_TIMECODE      = 0xE7;
    private static final int ID_SIMPLEBLOCK   = 0xA3;
    private static final int ID_BLOCKGROUP    = 0xA0;
    private static final int ID_BLOCK         = 0xA1;
    private static final int ID_BLOCKADDITIONS= 0x75A1;
    private static final int ID_BLOCKMORE     = 0xA6;
    private static final int ID_BLOCKADDID    = 0xEE;
    private static final int ID_BLOCKADDITIONAL = 0xA5;

    /** pts de cada frame de alpha, em microssegundos, na ordem do arquivo (= ordem de decodificacao). */
    final long[] ptsUs;
    /** posicao e tamanho do bitstream de cada frame de alpha dentro do array original. */
    final int[] offset;
    final int[] length;
    final int count;
    final String mime;
    final int width, height;
    /** duracao aproximada de um ciclo (ultimo pts + 1 frame). */
    final long durationUs;

    private WebmAlpha(long[] p, int[] o, int[] l, int n, String mime, int w, int h) {
        this.ptsUs = p; this.offset = o; this.length = l; this.count = n;
        this.mime = mime; this.width = w; this.height = h;
        long last = n > 0 ? p[n - 1] : 0;
        long step = n > 1 ? Math.max(1000, p[n - 1] - p[n - 2]) : 33333;
        this.durationUs = last + step;
    }

    /** @return indice do alpha, ou null se o arquivo nao e WebM, nao e VP8/VP9 ou nao tem alpha. */
    static WebmAlpha scan(byte[] d, int off, int len) {
        if (d == null || off < 0 || len < 8 || off + len > d.length) return null;
        try {
            return scanImpl(d, off, off + len);
        } catch (RuntimeException e) {
            return null; // arquivo corrompido: trata como "sem alpha"
        }
    }

    private static WebmAlpha scanImpl(byte[] d, int pos, int end) {
        long scaleNs = 1000000L;
        long clusterTc = 0;

        // TrackEntry em andamento
        boolean inEntry = false;
        int curNum = -1, curType = -1, curW = 0, curH = 0;
        String curCodec = null;
        // trilha de video escolhida
        int vTrack = -1, vW = 0, vH = 0;
        String vCodec = null;

        long blockPts = 0;
        boolean blockOk = false;
        long addId = 1;

        long[] pts = new long[256];
        int[] offs = new int[256];
        int[] lens = new int[256];
        int n = 0;

        while (pos < end) {
            int b = d[pos] & 0xFF;
            if (b == 0) break;
            int idLen = Integer.numberOfLeadingZeros(b) - 24 + 1;
            if (idLen > 4 || pos + idLen >= end) break;
            int id = 0;
            for (int i = 0; i < idLen; i++) id = (id << 8) | (d[pos + i] & 0xFF);

            int sp = pos + idLen;
            int s0 = d[sp] & 0xFF;
            if (s0 == 0) break;
            int sLen = Integer.numberOfLeadingZeros(s0) - 24 + 1;
            if (sp + sLen > end) break;
            long size = s0 & ((1 << (8 - sLen)) - 1);
            for (int i = 1; i < sLen; i++) size = (size << 8) | (d[sp + i] & 0xFF);
            boolean unknown = size == ((1L << (7 * sLen)) - 1);
            int dp = sp + sLen; // inicio dos dados

            // ---- elementos mestres em que entramos (o varredor e plano)
            switch (id) {
                case ID_SEGMENT: case ID_INFO: case ID_TRACKS: case ID_VIDEO:
                case ID_BLOCKADDITIONS:
                    pos = dp; continue;
                case ID_TRACKENTRY:
                    if (inEntry && vTrack < 0 && curType == 1) { vTrack = curNum; vCodec = curCodec; vW = curW; vH = curH; }
                    inEntry = true; curNum = -1; curType = -1; curW = 0; curH = 0; curCodec = null;
                    pos = dp; continue;
                case ID_CLUSTER:
                    if (inEntry && vTrack < 0 && curType == 1) { vTrack = curNum; vCodec = curCodec; vW = curW; vH = curH; }
                    inEntry = false;
                    clusterTc = 0;
                    pos = dp; continue;
                case ID_BLOCKGROUP:
                    blockOk = false; pos = dp; continue;
                case ID_BLOCKMORE:
                    addId = 1; pos = dp; continue;
                default:
                    break;
            }

            // ---- elementos folha: precisam de tamanho conhecido e dentro do arquivo
            if (unknown || size > end - dp) break;
            int sz = (int) size;

            switch (id) {
                case ID_TIMECODESCALE: scaleNs = readUInt(d, dp, sz); break;
                case ID_TRACKNUMBER:   curNum = (int) readUInt(d, dp, sz); break;
                case ID_TRACKTYPE:     curType = (int) readUInt(d, dp, sz); break;
                case ID_PIXELWIDTH:    curW = (int) readUInt(d, dp, sz); break;
                case ID_PIXELHEIGHT:   curH = (int) readUInt(d, dp, sz); break;
                case ID_CODECID:       curCodec = new String(d, dp, sz, java.nio.charset.Charset.forName("US-ASCII")); break;
                case ID_TIMECODE:      clusterTc = readUInt(d, dp, sz); break;
                case ID_SIMPLEBLOCK:
                case ID_BLOCK: {
                    blockOk = false;
                    if (sz < 4) break;
                    int t0 = d[dp] & 0xFF;
                    if (t0 == 0) break;
                    int tl = Integer.numberOfLeadingZeros(t0) - 24 + 1;
                    if (tl + 3 > sz) break;
                    long tn = t0 & ((1 << (8 - tl)) - 1);
                    for (int i = 1; i < tl; i++) tn = (tn << 8) | (d[dp + i] & 0xFF);
                    if (inEntry && vTrack < 0 && curType == 1) { vTrack = curNum; vCodec = curCodec; vW = curW; vH = curH; inEntry = false; }
                    if (tn != vTrack) break;
                    int rel = (short) (((d[dp + tl] & 0xFF) << 8) | (d[dp + tl + 1] & 0xFF));
                    blockPts = (clusterTc + rel) * scaleNs / 1000L;
                    blockOk = true;
                    break;
                }
                case ID_BLOCKADDID:    addId = readUInt(d, dp, sz); break;
                case ID_BLOCKADDITIONAL:
                    if (blockOk && addId == 1 && sz > 0) {
                        if (n == pts.length) {
                            pts = java.util.Arrays.copyOf(pts, n * 2);
                            offs = java.util.Arrays.copyOf(offs, n * 2);
                            lens = java.util.Arrays.copyOf(lens, n * 2);
                        }
                        pts[n] = blockPts; offs[n] = dp; lens[n] = sz; n++;
                    }
                    break;
                default:
                    break; // qualquer outro elemento: pulado pelo tamanho
            }
            pos = dp + sz;
        }

        if (n == 0 || vCodec == null) return null;
        String mime;
        if ("V_VP9".equals(vCodec)) mime = MIME_VP9;
        else if ("V_VP8".equals(vCodec)) mime = MIME_VP8;
        else return null;
        return new WebmAlpha(pts, offs, lens, n, mime, vW, vH);
    }

    private static long readUInt(byte[] d, int p, int sz) {
        long v = 0;
        for (int i = 0; i < sz && i < 8; i++) v = (v << 8) | (d[p + i] & 0xFF);
        return v;
    }
}
