package com.gdgohan.tapbattle.apk;

import android.graphics.Rect;
import android.media.Image;
import android.media.MediaCodec;
import android.media.MediaCodecInfo;
import android.media.MediaCodecList;
import android.media.MediaFormat;
import android.util.Log;

import java.nio.ByteBuffer;
import java.util.ArrayDeque;

/**
 * Decodifica, em Java (MediaCodec), o stream de alpha de um WebM VP8/VP9 com alpha.
 *
 * O MediaPlayer continua tocando o video normal (cor + audio). Este decoder le so os
 * blocos de alpha indexados por {@link WebmAlpha}, decodifica para memoria (ByteBuffer,
 * nao Surface: assim o valor do plano Y chega cru, sem conversao de faixa de cor) e
 * guarda os frames numa fila pequena. O {@link VideoTexture} pede, a cada frame, o frame
 * de alpha que corresponde a posicao atual do MediaPlayer.
 *
 * Preferimos decoder de software (OMX.google.* / c2.android.*): o formato de saida e
 * previsivel (planar) e nao disputa a instancia de hardware com o MediaPlayer.
 *
 * REQUER API 21+ (getInputBuffer/getOutputImage). Quem chama deve checar SDK_INT >= 21.
 * A thread de decodificacao cicla o video para sempre (o jogo toca com looping); cada frame
 * carrega o numero do ciclo para o consumidor nao misturar o fim de um ciclo com o inicio do outro.
 */
final class AlphaDecoder implements Runnable {
    private static final String TAG = "AlphaDecoder";

    /** Quantos frames de alpha ficam decodificados a frente (memoria = POOL * largura * altura bytes). */
    private static final int POOL = 8;
    /** O ciclo de loop vai nos bits altos do pts que o codec carrega (ele so repassa o valor). */
    private static final int LOOP_SHIFT = 40;
    private static final long PTS_MASK = (1L << LOOP_SHIFT) - 1;

    static final class Frame {
        long ptsUs;
        int loop;
        long abs;   // numero absoluto do frame = ciclo * total + indice do bloco no arquivo
        int w, h;
        ByteBuffer buf; // w*h bytes, 1 byte de alpha por pixel
        boolean cached; // frame do cache: compartilhado, NAO devolver ao pool
    }

    /**
     * MODO CACHE (padrao): decodifica o alpha UMA vez, guarda todos os frames e escolhe o frame
     * direto pela posicao do video (busca por pts). Sem fila, sem contagem de ciclos, sem flush:
     * o alpha nunca fica adiantado/atrasado nem preso num ciclo errado. So cai no modo streaming
     * (fila + ciclos) se o clipe nao couber neste orcamento de memoria.
     */
    private static final long MAX_CACHE_BYTES = 64L * 1024 * 1024;
    private volatile boolean cacheMode = true;
    private final Frame[] cacheArr;
    private volatile int cacheCount = 0;
    private volatile boolean cacheDone = false;
    private int lastIdx = -1;
    private ByteBuffer lastBuf; // buffer que ja esta na textura (evita reenviar a mesma mascara)

    private final WebmAlpha idx;
    private final byte[] data;
    private MediaCodec codec;
    private Thread thread;
    private volatile boolean stop;
    private volatile boolean failed;
    /** Incrementa a cada restart(): a thread de decodificacao da flush e volta ao frame 0. */
    private volatile int restartGen = 0;

    private final Object lock = new Object();
    private final ArrayDeque<Frame> ready = new ArrayDeque<Frame>();
    private final ArrayDeque<Frame> free = new ArrayDeque<Frame>();

    // estado do consumidor (thread GL)
    private int curLoop = 0;
    private long lastPosUs = -1;
    private final long wrapBackUs;

    private AlphaDecoder(WebmAlpha idx, byte[] data) {
        this.idx = idx;
        this.data = data;
        // a posicao so "volta" desse tanto quando o video deu a volta (metade do ciclo, minimo 20 ms)
        this.wrapBackUs = Math.max(20000L, idx.durationUs / 2);
        // sempre tenta o cache: quadros de alpha iguais dividem o mesmo buffer (mascara fixa = 1 buffer)
        this.cacheArr = new Frame[idx.count + 16];
        Log.i(TAG, "alpha " + idx.width + "x" + idx.height + " frames=" + idx.count
                + " modo=cache");
        for (int i = 0; i < POOL; i++) free.add(new Frame());
    }

    /** @return decoder rodando, ou null se o arquivo nao tem alpha / o codec falhou (nada vaza). */
    static AlphaDecoder open(byte[] data, int off, int len) {
        WebmAlpha idx = WebmAlpha.scan(data, off, len);
        if (idx == null) return null;
        AlphaDecoder d = new AlphaDecoder(idx, data);
        try {
            if (d.start()) return d;
        } catch (Throwable t) {
            Log.e(TAG, "open falhou: " + t);
        }
        d.release();
        return null;
    }

    int getWidth()  { return idx.width; }
    int getHeight() { return idx.height; }
    boolean isFailed() { return failed; }

    private boolean start() throws Exception {
        if (idx.width <= 0 || idx.height <= 0) return false;
        MediaFormat fmt = MediaFormat.createVideoFormat(idx.mime, idx.width, idx.height);
        fmt.setInteger(MediaFormat.KEY_COLOR_FORMAT,
                MediaCodecInfo.CodecCapabilities.COLOR_FormatYUV420Flexible);
        String name = pickSoftwareDecoder(idx.mime);
        codec = (name != null) ? MediaCodec.createByCodecName(name) : MediaCodec.createDecoderByType(idx.mime);
        codec.configure(fmt, null, null, 0);
        codec.start();
        thread = new Thread(this, "AlphaDecoder");
        thread.setDaemon(true);
        thread.start();
        return true;
    }

    private static String pickSoftwareDecoder(String mime) {
        try {
            MediaCodecInfo[] infos = new MediaCodecList(MediaCodecList.REGULAR_CODECS).getCodecInfos();
            for (MediaCodecInfo ci : infos) {
                if (ci.isEncoder()) continue;
                String n = ci.getName();
                if (!(n.startsWith("OMX.google.") || n.startsWith("c2.android."))) continue;
                for (String t : ci.getSupportedTypes()) {
                    if (t.equalsIgnoreCase(mime)) return n;
                }
            }
        } catch (Throwable ignored) {}
        return null;
    }

    // ---------------------------------------------------------- thread de decodificacao

    @Override
    public void run() {
        if (cacheMode) {
            runCache();
            if (cacheMode) return;
            // o alpha muda demais para o orcamento de memoria: recomeca em modo streaming
            try {
                codec.flush();
            } catch (Throwable t) {
                Log.e(TAG, "flush falhou: " + t);
                failed = true;
                try { codec.release(); } catch (Throwable ignored) {}
                codec = null;
                return;
            }
        }
        MediaCodec.BufferInfo info = new MediaCodec.BufferInfo();
        int next = 0;      // proximo frame de alpha a entrar no codec
        int loop = 0;      // ciclo atual da alimentacao
        Frame cur = null;  // frame livre reservado para a proxima saida
        int seenGen = 0;   // ultima geracao de restart() ja tratada por esta thread
        try {
            while (!stop) {
                // 0) restart(): descarta o que o codec tinha em andamento e recomeca do frame 0
                int g = restartGen;
                if (g != seenGen) {
                    seenGen = g;
                    codec.flush();
                    next = 0;
                    loop = 0;
                }

                // 1) alimenta o codec (ciclico: ao acabar volta ao primeiro keyframe sem flush)
                for (int guard = 0; guard < 4; guard++) {
                    int in = codec.dequeueInputBuffer(0);
                    if (in < 0) break;
                    ByteBuffer ib = codec.getInputBuffer(in);
                    int n = idx.length[next];
                    long ptsTag = (((long) loop) << LOOP_SHIFT) | (idx.ptsUs[next] & PTS_MASK);
                    if (ib != null && n <= ib.capacity()) {
                        ib.clear();
                        ib.put(data, idx.offset[next], n);
                        codec.queueInputBuffer(in, 0, n, ptsTag, 0);
                    } else {
                        codec.queueInputBuffer(in, 0, 0, ptsTag, 0); // devolve o buffer sem dados
                    }
                    if (++next >= idx.count) { next = 0; loop++; }
                }

                // 2) so retira saida se houver um frame livre (e o back-pressure: sem frame livre o
                //    decoder para sozinho e nao gasta CPU a toa)
                if (cur == null) {
                    synchronized (lock) {
                        cur = free.pollFirst();
                        if (cur == null) {
                            try { lock.wait(4); } catch (InterruptedException e) { break; }
                            continue;
                        }
                    }
                }

                int o = codec.dequeueOutputBuffer(info, 4000);
                if (o >= 0) {
                    boolean ok = false;
                    try {
                        ok = fill(cur, o, info.presentationTimeUs);
                    } finally {
                        codec.releaseOutputBuffer(o, false);
                    }
                    if (ok) {
                        synchronized (lock) {
                            // frame de antes de um restart(): descarta, nao pode entrar na fila nova
                            if (seenGen == restartGen) ready.addLast(cur);
                            else free.addLast(cur);
                            lock.notifyAll();
                        }
                        cur = null;
                    }
                }
            }
        } catch (Throwable t) {
            Log.e(TAG, "thread falhou: " + t);
            failed = true;
        } finally {
            try { codec.stop(); } catch (Throwable ignored) {}
            try { codec.release(); } catch (Throwable ignored) {}
            codec = null;
            synchronized (lock) { lock.notifyAll(); }
        }
    }

    /** Modo cache: decodifica o clipe inteiro uma vez, em ordem, e guarda cada frame de alpha. */
    private void runCache() {
        MediaCodec.BufferInfo info = new MediaCodec.BufferInfo();
        int fed = 0;
        boolean eosSent = false, outDone = false;
        Frame scratch = null; // destino da decodificacao, reaproveitado enquanto o quadro se repete
        Frame unique = null;  // ultimo quadro com buffer proprio
        long bytes = 0;
        try {
            while (!stop && !outDone) {
                if (!eosSent) {
                    int in = codec.dequeueInputBuffer(2000);
                    if (in >= 0) {
                        if (fed < idx.count) {
                            ByteBuffer ib = codec.getInputBuffer(in);
                            int n = idx.length[fed];
                            if (ib != null && n <= ib.capacity()) {
                                ib.clear();
                                ib.put(data, idx.offset[fed], n);
                                codec.queueInputBuffer(in, 0, n, idx.ptsUs[fed], 0);
                            } else {
                                codec.queueInputBuffer(in, 0, 0, idx.ptsUs[fed], 0);
                            }
                            fed++;
                        } else {
                            codec.queueInputBuffer(in, 0, 0, 0, MediaCodec.BUFFER_FLAG_END_OF_STREAM);
                            eosSent = true;
                        }
                    }
                }
                int o = codec.dequeueOutputBuffer(info, 2000);
                if (o >= 0) {
                    boolean eos = (info.flags & MediaCodec.BUFFER_FLAG_END_OF_STREAM) != 0;
                    try {
                        if (!eos || info.size > 0) {
                            if (scratch == null) scratch = new Frame();
                            if (fill(scratch, o, info.presentationTimeUs) && cacheCount < cacheArr.length) {
                                Frame f;
                                if (unique != null && sameAlpha(unique, scratch)) {
                                    f = new Frame();
                                    f.buf = unique.buf;
                                    f.w = unique.w;
                                    f.h = unique.h;
                                    f.ptsUs = scratch.ptsUs;
                                    f.abs = scratch.abs;
                                } else {
                                    f = unique = scratch;
                                    scratch = null;
                                    bytes += (long) f.w * f.h;
                                }
                                f.cached = true;
                                cacheArr[cacheCount] = f;   // publica o frame antes do contador
                                cacheCount = cacheCount + 1;
                            }
                        }
                    } finally {
                        codec.releaseOutputBuffer(o, false);
                    }
                    if (eos) outDone = true;
                    if (bytes > MAX_CACHE_BYTES) {
                        Log.i(TAG, "alpha variavel demais para o cache, usando streaming");
                        synchronized (lock) { cacheMode = false; }
                        return;
                    }
                }
            }
            cacheDone = true;
            Log.i(TAG, "alpha em cache: " + cacheCount + "/" + idx.count + " frames");
            if (VideoLog.DEBUG) {
                int n = cacheCount, blank = 0, lo = 255, hi = 0;
                StringBuilder sbm = new StringBuilder();
                for (int i = 0; i < n; i++) {
                    int m = meanAlpha(cacheArr[i]);
                    if (m < 3) blank++;
                    lo = Math.min(lo, m);
                    hi = Math.max(hi, m);
                    if (n <= 150) sbm.append(' ').append(m);
                }
                VideoLog.log("alpha cache pronto: " + n + "/" + idx.count + " frames, "
                        + idx.width + "x" + idx.height + ", pts " + (n > 0 ? cacheArr[0].ptsUs / 1000 : -1)
                        + ".." + (n > 0 ? cacheArr[n - 1].ptsUs / 1000 : -1) + "ms, vazios(<3)=" + blank
                        + ", media min/max=" + lo + "/" + hi);
                if (n <= 150) VideoLog.log("alpha medio por frame:" + sbm);
            }
        } catch (Throwable t) {
            Log.e(TAG, "thread (cache) falhou: " + t);
            if (cacheCount == 0) failed = true; // com frames ja guardados, segue usando o que tem
        } finally {
            if (cacheMode) { // em streaming o codec continua em uso
                try { codec.stop(); } catch (Throwable ignored) {}
                try { codec.release(); } catch (Throwable ignored) {}
                codec = null;
            }
            synchronized (lock) { lock.notifyAll(); }
        }
    }

    /**
     * Mesma mascara? Ignora o ruido de compressao: amostra 1 de cada 7 pixels e aceita ate 0,4%
     * deles com diferenca acima de 32 (em 255).
     */
    private static boolean sameAlpha(Frame a, Frame b) {
        if (a.w != b.w || a.h != b.h) return false;
        int total = a.w * a.h;
        int limit = total / 7 / 250;
        int diff = 0;
        for (int i = 0; i < total; i += 7) {
            int d = (a.buf.get(i) & 0xFF) - (b.buf.get(i) & 0xFF);
            if ((d > 32 || d < -32) && ++diff > limit) return false;
        }
        return true;
    }

    /** Copia o plano Y (= alpha) do frame decodificado para f.buf, sem padding de linha. */
    private boolean fill(Frame f, int outIndex, long taggedPts) {
        Image img = codec.getOutputImage(outIndex);
        if (img == null) return false;
        try {
            Rect crop = img.getCropRect();
            if (crop == null || crop.width() <= 0 || crop.height() <= 0) {
                crop = new Rect(0, 0, img.getWidth(), img.getHeight());
            }
            int w = crop.width(), h = crop.height();
            if (w <= 0 || h <= 0) return false;
            Image.Plane p = img.getPlanes()[0];
            ByteBuffer src = p.getBuffer();
            int rs = p.getRowStride();
            int ps = p.getPixelStride();

            if (f.buf == null || f.buf.capacity() < w * h) f.buf = ByteBuffer.allocateDirect(w * h);
            ByteBuffer dst = f.buf;
            dst.clear();
            for (int y = 0; y < h; y++) {
                int row = (crop.top + y) * rs + crop.left * ps;
                if (ps == 1) {
                    src.clear();
                    src.limit(row + w);
                    src.position(row);
                    dst.put(src);
                } else {
                    for (int x = 0; x < w; x++) dst.put(src.get(row + x * ps));
                }
            }
            dst.position(0);
            dst.limit(w * h);
            f.w = w;
            f.h = h;
            f.ptsUs = taggedPts & PTS_MASK;
            f.loop = (int) (taggedPts >>> LOOP_SHIFT);
            f.abs = (long) f.loop * idx.count + indexAt(f.ptsUs);
            return true;
        } finally {
            img.close();
        }
    }

    // ------------------------------------------------------------ consumidor (thread GL)

    /** Espera (ate timeoutMs) o primeiro frame decodificado, para o video nao comecar "opaco". */
    boolean awaitFirstFrame(long timeoutMs) {
        long until = System.currentTimeMillis() + timeoutMs;
        if (cacheMode) {
            while (cacheCount == 0 && !failed && !stop && System.currentTimeMillis() < until) {
                try { Thread.sleep(5); } catch (InterruptedException e) { return false; }
            }
            return cacheCount > 0;
        }
        synchronized (lock) {
            while (ready.isEmpty() && !failed && !stop) {
                long left = until - System.currentTimeMillis();
                if (left <= 0) return false;
                try { lock.wait(left); } catch (InterruptedException e) { return false; }
            }
            return !ready.isEmpty();
        }
    }

    /**
     * Frame de alpha mais recente cujo pts ja foi alcancado pela posicao de reproducao.
     * @return um frame NOVO (devolver com {@link #recycle}), ou null se continua valendo o anterior.
     */
    Frame pick(long posUs, long toleranceUs) {
        if (cacheMode) {
            int n = cacheCount;
            if (n == 0) return null;
            long target = posUs + toleranceUs;
            int lo = 0, hi = n - 1, best = 0;
            while (lo <= hi) {            // ultimo frame com pts <= posicao (+ tolerancia)
                int mid = (lo + hi) >>> 1;
                if (cacheArr[mid].ptsUs <= target) { best = mid; lo = mid + 1; } else { hi = mid - 1; }
            }
            if (best == lastIdx) return null; // mesmo frame que ja esta na textura
            lastIdx = best;
            return cacheArr[best];
        }
        if (lastPosUs >= 0 && posUs + wrapBackUs < lastPosUs) curLoop++; // o video deu a volta
        lastPosUs = posUs;
        Frame chosen = null;
        synchronized (lock) {
            for (;;) {
                Frame h = ready.peekFirst();
                if (h == null) break;
                boolean take = h.loop < curLoop || (h.loop == curLoop && h.ptsUs <= posUs + toleranceUs);
                if (!take) break;
                ready.pollFirst();
                if (chosen != null) free.addLast(chosen); // pulado: nao chegou a ser mostrado
                chosen = h;
            }
            lock.notifyAll();
        }
        return chosen;
    }

    /**
     * Recomeca o alpha do frame 0 (chamar na thread GL, junto com o seekTo(0) do video de cor).
     * Esvazia a fila e zera o estado de ciclo do consumidor.
     */
    void restart() {
        if (cacheMode) { lastIdx = -1; lastBuf = null; return; } // o cache vale para qualquer posicao: so reenvia o frame
        synchronized (lock) {
            restartGen++;
            Frame f;
            while ((f = ready.pollFirst()) != null) free.addLast(f);
            lock.notifyAll();
        }
        curLoop = 0;
        lastPosUs = -1;
    }

    /** Media aproximada do alpha (0-255) de um frame, amostrando 1 de cada 7 pixels. So diagnostico. */
    static int meanAlpha(Frame f) {
        try {
            ByteBuffer b = f.buf;
            int total = f.w * f.h;
            if (b == null || total <= 0) return -1;
            long sum = 0;
            int c = 0;
            for (int i = 0; i < total; i += 7) { sum += b.get(i) & 0xFF; c++; }
            return c == 0 ? -1 : (int) (sum / c);
        } catch (Throwable t) {
            return -1;
        }
    }

    int frameCount() { return idx.count; }

    /** Indice (no arquivo) do ultimo frame com pts <= posUs; 0 se posUs vem antes do primeiro. */
    int indexAt(long posUs) {
        int lo = 0, hi = idx.count - 1, best = 0;
        while (lo <= hi) {
            int mid = (lo + hi) >>> 1;
            if (idx.ptsUs[mid] <= posUs) { best = mid; lo = mid + 1; } else { hi = mid - 1; }
        }
        return best;
    }

    /**
     * Escolhe o alpha pelo NUMERO do frame (contagem exata dos frames de cor ja exibidos), nao pela
     * posicao do player. No WebM com alpha cada bloco de cor traz o seu alpha, entao frame N de cor
     * = frame N de alpha. @return frame novo para subir na GPU, ou null se nada mudou.
     */
    Frame pickAbs(long target) {
        if (cacheMode) {
            int n = cacheCount;
            if (n == 0) return null;
            int i = (int) (target % idx.count);
            if (i >= n) i = n - 1;
            if (i == lastIdx) return null;
            lastIdx = i;
            if (cacheArr[i].buf == lastBuf) return null;
            lastBuf = cacheArr[i].buf;
            return cacheArr[i];
        }
        Frame chosen = null;
        synchronized (lock) {
            while (true) {
                Frame h = ready.peekFirst();
                if (h == null || h.abs > target) break;
                ready.pollFirst();
                if (chosen != null) free.addLast(chosen);
                chosen = h;
            }
            if (chosen != null) lock.notifyAll();
        }
        return chosen;
    }

    void recycle(Frame f) {
        if (f == null || f.cached) return;
        synchronized (lock) {
            free.addLast(f);
            lock.notifyAll();
        }
    }

    void release() {
        stop = true;
        synchronized (lock) { lock.notifyAll(); }
        Thread t = thread;
        if (t != null && t != Thread.currentThread()) {
            try { t.join(400); } catch (InterruptedException ignored) {}
        }
        if (t == null) { // start() falhou antes de criar a thread
            try { if (codec != null) codec.release(); } catch (Throwable ignored) {}
            codec = null;
        }
    }
}
