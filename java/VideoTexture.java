package com.gdgohan.tapbattle.apk;

import android.graphics.SurfaceTexture;
import android.media.MediaPlayer;
import android.opengl.GLES11Ext;
import android.opengl.GLES20;
import android.os.Build;
import android.util.Log;
import android.view.Surface;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.FloatBuffer;

/**
 * Toca um video (mp4/webm) e copia cada frame para uma textura GL_TEXTURE_2D NORMAL
 * (a mesma que o resto do jogo ja usa), entao o renderer nao precisa de shader
 * samplerExternalOES nem de nenhuma mudanca.
 *
 * Funcionamento: MediaPlayer -> Surface(SurfaceTexture) -> textura OES -> (shader) -> FBO
 * cuja cor anexada e a textura 2D do jogo.
 *
 * TRANSPARENCIA: o MediaPlayer/MediaCodec do Android descarta o canal alpha do WebM (VP8/VP9
 * com alpha). Para webm com alpha, o stream de alpha e extraido em Java (WebmAlpha),
 * decodificado por um MediaCodec proprio (AlphaDecoder) e combinado com a cor no shader
 * (textura GL_LUMINANCE na unidade 1). Sem alpha / abaixo de API 21 / em mp4, nada muda.
 *
 * REQUER API 14+ (MediaPlayer.setSurface). Quem chama (AndroidGLTexture) so deve
 * criar esta classe depois de checar SDK_INT >= 14. Esta classe NAO implementa
 * interfaces da API 11+/14+ de proposito, para poder ser carregada sem erro mesmo
 * que alguem a referencie em aparelhos antigos.
 *
 * Todos os metodos GL devem rodar na thread GL.
 */
final class VideoTexture {
    private static final String TAG = "VideoTexture";

    /** Liga/desliga o tratamento de alpha (false = comportamento antigo, sempre opaco). */
    private static final boolean ALPHA_ENABLED = true;
    /** Frame de alpha vale se pts <= posicao do MediaPlayer + isto (us). Ajuste fino de sincronia. */
    private static final long ALPHA_TOLERANCE_US = 8000L;
    /** Deslocamento fixo somado a posicao do MediaPlayer (us). Positivo = alpha adianta. */
    private static final long ALPHA_OFFSET_US = 0L;
    /** Quanto esperar o 1o frame de alpha antes de dar play (ms). */
    private static final long ALPHA_WAIT_MS = 600L;
    /** true = multiplica rgb pelo alpha (so use se o blend do jogo for GL_ONE, GL_ONE_MINUS_SRC_ALPHA). */
    private static final boolean PREMULTIPLY = false;

    private static final String VERTEX =
            "uniform mat4 uSTMatrix;\n" +
            "attribute vec4 aPosition;\n" +
            "attribute vec4 aTexCoord;\n" +
            "varying vec2 vTexCoord;\n" +
            "varying vec2 vAlphaCoord;\n" +
            "void main() {\n" +
            "  gl_Position = aPosition;\n" +
            "  vTexCoord = (uSTMatrix * aTexCoord).xy;\n" +
            // o alpha nao passa pela matriz do SurfaceTexture: a linha 0 do plano Y ja e o topo
            "  vAlphaCoord = aPosition.xy * 0.5 + 0.5;\n" +
            "}\n";

    private static final String FRAGMENT =
            "#extension GL_OES_EGL_image_external : require\n" +
            "precision mediump float;\n" +
            "varying vec2 vTexCoord;\n" +
            "varying vec2 vAlphaCoord;\n" +
            "uniform samplerExternalOES sTexture;\n" +
            "uniform sampler2D sAlpha;\n" +
            "uniform float uUseAlpha;\n" +
            "void main() {\n" +
            "  vec4 c = texture2D(sTexture, vTexCoord);\n" +
            "  float a = mix(c.a, texture2D(sAlpha, vAlphaCoord).r, uUseAlpha);\n" +
            (PREMULTIPLY
                ? "  gl_FragColor = vec4(c.rgb * a, a);\n"
                : "  gl_FragColor = vec4(c.rgb, a);\n") +
            "}\n";

    // x, y, u, v. O topo do video vai para a linha 0 da textura (mesma convencao do Bitmap).
    private static final float[] QUAD = {
            -1f, -1f, 0f, 1f,
             1f, -1f, 1f, 1f,
            -1f,  1f, 0f, 0f,
             1f,  1f, 1f, 0f
    };

    /** true = video com alpha real e sempre desenhado com blend normal (ignora as flags aditivas do mpt). */
    static final boolean FORCE_NORMAL_BLEND = true;
    private static final java.util.Set<Integer> ALPHA_TEXTURES =
            java.util.Collections.synchronizedSet(new java.util.HashSet<Integer>());

    /** Graphics2D pergunta se a textura e um video com alpha. Barato: a maioria das vezes o conjunto esta vazio. */
    static boolean isAlphaTexture(int texId) {
        if (!FORCE_NORMAL_BLEND || ALPHA_TEXTURES.isEmpty()) return false;
        return ALPHA_TEXTURES.contains(texId);
    }
    private int targetTexId = 0;

    /** Todos os videos abertos, para pausar/soltar quando o app sai de cena ou fecha. */
    private static final java.util.Set<VideoTexture> ALL =
            java.util.Collections.synchronizedSet(new java.util.LinkedHashSet<VideoTexture>());
    /** true enquanto o app esta pausado/parado: nenhum video pode tocar (senao o audio segue em segundo plano). */
    private static volatile boolean appPaused = false;

    private static VideoTexture[] snapshotAll() {
        synchronized (ALL) { return ALL.toArray(new VideoTexture[0]); }
    }

    /** Activity/GLView em onPause/onStop: para o audio e o video de todos. */
    static void pauseAll() {
        appPaused = true;
        for (VideoTexture v : snapshotAll()) v.pause();
    }

    /** onResume: retoma so os que estavam ativos (sendo desenhados pelo mpt). */
    static void resumeAll() {
        appPaused = false;
        for (VideoTexture v : snapshotAll()) v.resume();
    }

    /** onDestroy / fechar: solta MediaPlayer, decoder e superficies SEM tocar em GL (qualquer thread). */
    static void releaseAll() {
        for (VideoTexture v : snapshotAll()) v.release(false);
        ALL.clear();
    }

    // ---- diagnostico: o que o JOGO fez com a textura (preenchido por Graphics2D.flash)
    private static int qCount = 0, qTintMin = 999, qTintMax = -1, qModes = 0;
    static void noteQuad(int drawMode, int tintAlpha) {
        qCount++;
        if (tintAlpha < qTintMin) qTintMin = tintAlpha;
        if (tintAlpha > qTintMax) qTintMax = tintAlpha;
        if (drawMode >= 0 && drawMode < 31) qModes |= (1 << drawMode);
    }

    // ---- diagnostico: o que ficou DENTRO da textura do video (sonda de uma linha do FBO)
    private java.nio.ByteBuffer probeBuf;
    private float avgLuma = -1f, avgAlpha = -1f;
    private int probeN = 0, probeEvents = 0, stLmin = 999, stLmax = -1, stAmin = 999, stAmax = -1, stGlErr = 0;

    private void probeFbo() {
        if (!VideoLog.DEBUG) return;
        try {
            if (probeBuf == null) probeBuf = java.nio.ByteBuffer.allocateDirect(width * 4);
            probeBuf.clear();
            GLES20.glReadPixels(0, height / 2, width, 1, GLES20.GL_RGBA, GLES20.GL_UNSIGNED_BYTE, probeBuf);
            int err = GLES20.glGetError();
            if (err != 0) { stGlErr++; if (stGlErr < 5) VideoLog.log("tex=" + targetTexId + " glError=0x" + Integer.toHexString(err)); }
            long l = 0, a = 0;
            int n = 0;
            for (int x = 0; x < width; x += 4) {
                int o = x * 4;
                int r = probeBuf.get(o) & 255, g = probeBuf.get(o + 1) & 255, b = probeBuf.get(o + 2) & 255;
                l += (r * 3 + g * 6 + b) / 10;
                a += probeBuf.get(o + 3) & 255;
                n++;
            }
            int luma = (int) (l / n), al = (int) (a / n);
            if (luma < stLmin) stLmin = luma;
            if (luma > stLmax) stLmax = luma;
            if (al < stAmin) stAmin = al;
            if (al > stAmax) stAmax = al;
            probeN++;
            if (avgLuma < 0) { avgLuma = luma; avgAlpha = al; }
            if (probeN > 20 && probeEvents < 60
                    && (Math.abs(luma - avgLuma) > 25 || Math.abs(al - avgAlpha) > 25)) {
                probeEvents++;
                VideoLog.log("tex=" + targetTexId + " TEXTURA MUDOU BRUSCO: luma " + luma + " (media " + (int) avgLuma
                        + ") alpha " + al + " (media " + (int) avgAlpha + ") ord=" + colorOrd);
            }
            avgLuma = avgLuma * 0.9f + luma * 0.1f;
            avgAlpha = avgAlpha * 0.9f + al * 0.1f;
        } catch (Throwable t) {
            // sonda nunca pode derrubar o jogo
        }
    }

    private MediaPlayer player;
    private SurfaceTexture surfaceTexture;
    private Surface surface;
    private int oesTex, fbo, program;
    private int aPos, aTex, uMatrix, uSampler, uAlphaSampler, uUseAlpha;

    // alpha (webm VP8/VP9 com alpha)
    private AlphaDecoder alpha;
    private int alphaTex, alphaW, alphaH;
    private boolean alphaValid = false;
    private int width, height;
    private final float[] stMatrix = new float[16];
    private final FloatBuffer quad;
    /**
     * Quantos frames o decoder ja enfileirou no SurfaceTexture e ainda nao foram consumidos.
     * Antes era um boolean: dois frames entre duas atualizacoes viravam um aviso so, sobrava um
     * buffer na fila para sempre, a cor ficava atrasada em relacao ao alpha (pisca) e, com a fila
     * cheia, o decoder travava (so o audio continuava).
     */
    private final java.util.concurrent.atomic.AtomicInteger pending =
            new java.util.concurrent.atomic.AtomicInteger(0);
    private volatile boolean failed = false;
    private boolean released = false;

    /** Quantos quadros do jogo sem ninguem pedir a imagem antes de pausar o video. */
    private static final int IDLE_FRAMES_BEFORE_PAUSE = 8;
    /** Se o seekTo(0) nao avisar que terminou, da play assim mesmo depois disso (ms). */
    private static final long SEEK_TIMEOUT_MS = 600L;
    /** true = o video esta (ou esta prestes a estar) tocando; so fica true enquanto o mpt desenha a imagem. */
    private volatile boolean active = false;
    private volatile boolean seeking = false;
    private long seekStartMs = 0;
    private int idleFrames = 0;

    // ---- sincronia alpha x cor por CONTAGEM de frames (ver alphaTarget)
    private long colorOrd = -1;                 // indice do ultimo frame de cor exibido desde a ativacao
    private final int[] ordDiffs = new int[15]; // janela: (indice pela posicao) - (indice pela contagem)
    private int ordDn = 0, ordLogLeft = 0, stDmin = 99, stDmax = -99;

    // ---- diagnostico (ver VideoLog): contadores por segundo
    private long stT = 0, lastPosLog = -1, stPos = 0;
    private int stDraws, stDrain, stNoFrame, stSeekWait, stWait, stUp, stBlank, stWantY, stWantN, lastMean = -1;

    private void stats() {
        if (!VideoLog.DEBUG) return;
        long now = System.currentTimeMillis();
        if (now - stT < 1000) return;
        stT = now;
        VideoLog.log("tex=" + targetTexId + " draw=" + stDraws + " drain=" + stDrain
                + " semFrame=" + stNoFrame + " aguardaSeek=" + stSeekWait
                + " transparentePorAlpha=" + stWait + " uploadsAlpha=" + stUp
                + " alphaVazio=" + stBlank + " alphaMedio=" + lastMean
                + " pos=" + (stPos / 1000) + "ms pedido(s/n)=" + stWantY + "/" + stWantN
                + " alphaValido=" + alphaValid + " ord=" + colorOrd + " dif(pos-ord)=" + stDmin + ".." + stDmax
                + " | TEXTURA luma=" + stLmin + ".." + stLmax + " alpha=" + stAmin + ".." + stAmax
                + " glErr=" + stGlErr
                + " | JOGO desenhou=" + qCount + "x tintAlpha=" + qTintMin + ".." + qTintMax + " modos=0x" + Integer.toHexString(qModes));
        stDraws = stDrain = stNoFrame = stSeekWait = stWait = stUp = stBlank = stWantY = stWantN = 0;
        stDmin = 99; stDmax = -99;
        stLmin = 999; stLmax = -1; stAmin = 999; stAmax = -1;
        qCount = 0; qTintMin = 999; qTintMax = -1; qModes = 0;
    }

    private VideoTexture() {
        quad = ByteBuffer.allocateDirect(QUAD.length * 4).order(ByteOrder.nativeOrder()).asFloatBuffer();
        quad.put(QUAD).position(0);
    }

    /**
     * @param targetTex id de uma textura 2D ja gerada (glGenTextures); aqui so alocamos o
     *                  armazenamento e escrevemos nela. A posse continua com quem chamou.
     * @return instancia tocando, ou null se falhou (nada vaza).
     */
    static VideoTexture open(File cacheDir, byte[] data, int off, int len, String ext,
                             int targetTex, boolean smooth) {
        VideoTexture v = new VideoTexture();
        try {
            if (v.init(cacheDir, data, off, len, ext, targetTex, smooth)) { ALL.add(v); return v; }
        } catch (Throwable t) {
            Log.e(TAG, "open falhou: " + t);
        }
        v.release(true);
        return null;
    }

    int getWidth()  { return width; }
    int getHeight() { return height; }

    // ------------------------------------------------------------------ init

    private boolean init(File cacheDir, byte[] data, int off, int len, String ext,
                         int targetTex, boolean smooth) throws Exception {
        int[] s = new int[1];
        GLES20.glGetIntegerv(GLES20.GL_FRAMEBUFFER_BINDING, s, 0);
        int prevFbo = s[0];
        GLES20.glGetIntegerv(GLES20.GL_TEXTURE_BINDING_2D, s, 0);
        int prevTex = s[0];
        try {
            program = buildProgram();
            if (program == 0) return false;
            aPos = GLES20.glGetAttribLocation(program, "aPosition");
            aTex = GLES20.glGetAttribLocation(program, "aTexCoord");
            uMatrix = GLES20.glGetUniformLocation(program, "uSTMatrix");
            uSampler = GLES20.glGetUniformLocation(program, "sTexture");
            uAlphaSampler = GLES20.glGetUniformLocation(program, "sAlpha");
            uUseAlpha = GLES20.glGetUniformLocation(program, "uUseAlpha");

            // textura externa que recebe os frames do decoder
            GLES20.glGenTextures(1, s, 0);
            oesTex = s[0];
            GLES20.glBindTexture(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, oesTex);
            GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_MIN_FILTER, GLES20.GL_LINEAR);
            GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_MAG_FILTER, GLES20.GL_LINEAR);
            GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_WRAP_S, GLES20.GL_CLAMP_TO_EDGE);
            GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_WRAP_T, GLES20.GL_CLAMP_TO_EDGE);

            surfaceTexture = new SurfaceTexture(oesTex);
            surfaceTexture.setOnFrameAvailableListener(new SurfaceTexture.OnFrameAvailableListener() {
                @Override
                public void onFrameAvailable(SurfaceTexture st) {
                    pending.incrementAndGet();
                }
            });
            surface = new Surface(surfaceTexture);

            player = new MediaPlayer();
            player.setOnErrorListener(new MediaPlayer.OnErrorListener() {
                @Override
                public boolean onError(MediaPlayer mp, int what, int extra) {
                    Log.e(TAG, "MediaPlayer erro what=" + what + " extra=" + extra);
                    failed = true;
                    return true;
                }
            });
            player.setSurface(surface);
            player.setOnSeekCompleteListener(new MediaPlayer.OnSeekCompleteListener() {
                @Override
                public void onSeekComplete(MediaPlayer mp) {
                    seeking = false;
                    VideoLog.log("tex=" + targetTexId + " seekComplete active=" + active);
                    // so toca se ainda houver quem esteja desenhando a imagem
                    if (active && !released && !appPaused) {
                        try { mp.start(); } catch (Throwable ignored) {}
                    }
                }
            });

            // MediaPlayer roda em outro processo: passamos um FileDescriptor (e nao o caminho)
            // para nao depender de permissao de leitura no cache privado do app.
            if (cacheDir == null) return false;
            File tmp = new File(cacheDir, "vtex_" + System.nanoTime() + ext);
            FileOutputStream fos = new FileOutputStream(tmp);
            try { fos.write(data, off, len); } finally { fos.close(); }
            try {
                FileInputStream fis = new FileInputStream(tmp);
                try { player.setDataSource(fis.getFD()); } finally { fis.close(); }
                player.prepare();
            } finally {
                tmp.delete(); // o player ja duplicou o descritor; o arquivo nao e mais necessario
            }

            width = player.getVideoWidth();
            height = player.getVideoHeight();
            if (width <= 0 || height <= 0) return false;
            VideoLog.log("open " + width + "x" + height + " dur=" + player.getDuration() + "ms");

            // webm com alpha: stream de alpha decodificado a parte (so API 21+)
            if (ALPHA_ENABLED && Build.VERSION.SDK_INT >= 21
                    && FormatDetector.detect(data, off, len) == FormatDetector.WEBM) {
                try {
                    alpha = AlphaDecoder.open(data, off, len);
                } catch (Throwable t) {
                    Log.e(TAG, "alpha indisponivel: " + t);
                    alpha = null;
                }
                if (alpha != null) {
                    GLES20.glGenTextures(1, s, 0);
                    alphaTex = s[0];
                    GLES20.glBindTexture(GLES20.GL_TEXTURE_2D, alphaTex);
                    int af = smooth ? GLES20.GL_LINEAR : GLES20.GL_NEAREST;
                    GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_MIN_FILTER, af);
                    GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_MAG_FILTER, af);
                    GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_WRAP_S, GLES20.GL_CLAMP_TO_EDGE);
                    GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_WRAP_T, GLES20.GL_CLAMP_TO_EDGE);
                }
            }

            targetTexId = targetTex;
            if (alpha != null) ALPHA_TEXTURES.add(targetTex);
            VideoLog.log("tex=" + targetTex + " alpha=" + (alpha != null));

            // armazenamento da textura 2D de destino
            int filter = smooth ? GLES20.GL_LINEAR : GLES20.GL_NEAREST;
            GLES20.glBindTexture(GLES20.GL_TEXTURE_2D, targetTex);
            GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_MIN_FILTER, filter);
            GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_MAG_FILTER, filter);
            GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_WRAP_S, GLES20.GL_CLAMP_TO_EDGE);
            GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_WRAP_T, GLES20.GL_CLAMP_TO_EDGE);
            GLES20.glTexImage2D(GLES20.GL_TEXTURE_2D, 0, GLES20.GL_RGBA, width, height, 0,
                    GLES20.GL_RGBA, GLES20.GL_UNSIGNED_BYTE, null);

            GLES20.glGenFramebuffers(1, s, 0);
            fbo = s[0];
            GLES20.glBindFramebuffer(GLES20.GL_FRAMEBUFFER, fbo);
            GLES20.glFramebufferTexture2D(GLES20.GL_FRAMEBUFFER, GLES20.GL_COLOR_ATTACHMENT0,
                    GLES20.GL_TEXTURE_2D, targetTex, 0);
            if (GLES20.glCheckFramebufferStatus(GLES20.GL_FRAMEBUFFER) != GLES20.GL_FRAMEBUFFER_COMPLETE) {
                Log.e(TAG, "FBO incompleto");
                return false;
            }

            player.setLooping(true);
            player.setVolume(1f, 1f);
            // NAO da play aqui: o video so comeca quando o mpt pede a imagem pela primeira vez
            // (ver setWanted). Ate la a textura fica transparente.
            clearTarget();
            return true;
        } finally {
            GLES20.glBindFramebuffer(GLES20.GL_FRAMEBUFFER, prevFbo);
            GLES20.glBindTexture(GLES20.GL_TEXTURE_2D, prevTex);
        }
    }

    // ---------------------------------------------------------------- update

    /**
     * Chamar na thread GL, uma vez por frame do jogo, ANTES de update().
     * @param wanted true se, no quadro anterior, o mpt desenhou a imagem deste video.
     *               Comeca (do zero) ao ser pedido; pausa se ninguem pedir por alguns quadros.
     */
    void setWanted(boolean wanted) {
        if (released || failed) return;
        if (wanted) stWantY++; else stWantN++;
        if (wanted) {
            idleFrames = 0;
            if (!active) activate();
        } else if (active && ++idleFrames > IDLE_FRAMES_BEFORE_PAUSE) {
            deactivate();
        }
    }

    private void activate() {
        if (player == null) return;
        active = true;
        idleFrames = 0;
        VideoLog.log("tex=" + targetTexId + " ATIVA (restart do inicio)");
        colorOrd = -1; ordDn = 0; ordLogLeft = 10;
        drainFrames(); // frames de antes da pausa nao valem
        alphaValid = false;
        if (alpha != null) alpha.restart(); // alpha e cor recomecam juntos, do frame 0
        try {
            seeking = true;
            seekStartMs = System.currentTimeMillis();
            player.seekTo(0); // o play acontece em onSeekComplete
        } catch (Throwable t) {
            seeking = false;
            try { player.start(); } catch (Throwable ignored) {}
        }
    }

    /** Consome TODOS os frames pendentes (um updateTexImage por frame). Thread GL. */
    private int drainFrames() {
        int n = pending.getAndSet(0);
        for (int k = 0; k < n; k++) {
            try { surfaceTexture.updateTexImage(); } catch (Throwable t) { break; }
        }
        return n;
    }

    private void deactivate() {
        VideoLog.log("tex=" + targetTexId + " PAUSA (sem pedido por " + IDLE_FRAMES_BEFORE_PAUSE + " quadros)");
        active = false;
        seeking = false;
        idleFrames = 0;
        alphaValid = false;
        try { if (player != null && player.isPlaying()) player.pause(); } catch (Throwable ignored) {}
        clearTarget(); // quem desenhar a textura antes de reativar nao ve o ultimo frame preso
    }

    /** Limpa a textura de destino para transparente. Thread GL. */
    private void clearTarget() {
        if (fbo == 0) return;
        float[] cc = new float[4];
        int[] i = new int[1];
        GLES20.glGetIntegerv(GLES20.GL_FRAMEBUFFER_BINDING, i, 0);
        int prevFbo = i[0];
        GLES20.glGetFloatv(GLES20.GL_COLOR_CLEAR_VALUE, cc, 0);
        boolean scissor = GLES20.glIsEnabled(GLES20.GL_SCISSOR_TEST);
        GLES20.glDisable(GLES20.GL_SCISSOR_TEST);
        GLES20.glBindFramebuffer(GLES20.GL_FRAMEBUFFER, fbo);
        GLES20.glClearColor(0f, 0f, 0f, 0f);
        GLES20.glClear(GLES20.GL_COLOR_BUFFER_BIT);
        GLES20.glClearColor(cc[0], cc[1], cc[2], cc[3]);
        if (scissor) GLES20.glEnable(GLES20.GL_SCISSOR_TEST);
        GLES20.glBindFramebuffer(GLES20.GL_FRAMEBUFFER, prevFbo);
    }

    /** Chamar na thread GL, uma vez por frame do jogo. @return false se o video falhou. */
    boolean update() {
        if (released || failed) return false;
        if (appPaused) return true; // app em segundo plano: nada de tocar nem desenhar
        try {
            if (!active) {
                drainFrames(); // pausado: consome o que sobrou para a fila nunca encher
                return true;
            }
            if (seeking && System.currentTimeMillis() - seekStartMs > SEEK_TIMEOUT_MS) {
                seeking = false; // o aparelho nao avisou o fim do seek: segue assim mesmo
                VideoLog.log("tex=" + targetTexId + " seek sem aviso, play por timeout");
                try { player.start(); } catch (Throwable ignored) {}
            }
            // durante o seek getCurrentPosition() ainda devolve a posicao ANTIGA: casar o alpha
            // com ela desalinhava tudo (e contava um "loop" falso). Espera o seek terminar.
            if (seeking) { stSeekWait++; stats(); return true; }
            int got = drainFrames();
            if (got == 0) { stNoFrame++; stats(); return true; }
            stDrain += got;
            colorOrd += got; // cada frame de cor exibido avanca o alpha em exatamente 1
            surfaceTexture.getTransformMatrix(stMatrix);
            draw();
            stDraws++;
            stats();
            return true;
        } catch (Throwable t) {
            Log.e(TAG, "update falhou: " + t);
            failed = true;
            return false;
        }
    }

    void pause() {
        try { if (player != null && player.isPlaying()) player.pause(); } catch (Throwable ignored) {}
    }

    void resume() {
        try { if (active && !seeking && player != null && !player.isPlaying()) player.start(); } catch (Throwable ignored) {}
    }

    private void draw() {
        int[] i = new int[1];
        int[] vp = new int[4];
        GLES20.glGetIntegerv(GLES20.GL_VIEWPORT, vp, 0);
        GLES20.glGetIntegerv(GLES20.GL_FRAMEBUFFER_BINDING, i, 0);        int prevFbo = i[0];
        GLES20.glGetIntegerv(GLES20.GL_CURRENT_PROGRAM, i, 0);            int prevProg = i[0];
        GLES20.glGetIntegerv(GLES20.GL_ARRAY_BUFFER_BINDING, i, 0);       int prevArr = i[0];
        GLES20.glGetIntegerv(GLES20.GL_ACTIVE_TEXTURE, i, 0);             int prevActive = i[0];
        GLES20.glActiveTexture(GLES20.GL_TEXTURE0);
        GLES20.glGetIntegerv(GLES20.GL_TEXTURE_BINDING_2D, i, 0);         int prevTex2d = i[0];
        GLES20.glActiveTexture(GLES20.GL_TEXTURE1);
        GLES20.glGetIntegerv(GLES20.GL_TEXTURE_BINDING_2D, i, 0);         int prevTex1 = i[0];
        GLES20.glActiveTexture(GLES20.GL_TEXTURE0);
        boolean blend   = GLES20.glIsEnabled(GLES20.GL_BLEND);
        boolean depth   = GLES20.glIsEnabled(GLES20.GL_DEPTH_TEST);
        boolean scissor = GLES20.glIsEnabled(GLES20.GL_SCISSOR_TEST);
        boolean cull    = GLES20.glIsEnabled(GLES20.GL_CULL_FACE);
        GLES20.glGetVertexAttribiv(aPos, GLES20.GL_VERTEX_ATTRIB_ARRAY_ENABLED, i, 0); boolean posWas = i[0] != 0;
        GLES20.glGetVertexAttribiv(aTex, GLES20.GL_VERTEX_ATTRIB_ARRAY_ENABLED, i, 0); boolean texWas = i[0] != 0;

        GLES20.glBindFramebuffer(GLES20.GL_FRAMEBUFFER, fbo);
        GLES20.glViewport(0, 0, width, height);
        GLES20.glDisable(GLES20.GL_BLEND);
        GLES20.glDisable(GLES20.GL_DEPTH_TEST);
        GLES20.glDisable(GLES20.GL_SCISSOR_TEST);
        GLES20.glDisable(GLES20.GL_CULL_FACE);

        GLES20.glUseProgram(program);

        // alpha: sobe o frame novo (se houver) para a unidade 1 e liga o uniforme
        boolean useAlpha = updateAlpha();
        // alpha esperado mas ainda sem frame valido (inicio/restart): fica transparente em vez de
        // mostrar o frame de cor opaco (era isso que dava o "pisca")
        boolean waitAlpha = alpha != null && !alpha.isFailed() && !useAlpha;
        if (waitAlpha) {
            stWait++;
            float[] cc = new float[4];
            GLES20.glGetFloatv(GLES20.GL_COLOR_CLEAR_VALUE, cc, 0);
            GLES20.glClearColor(0f, 0f, 0f, 0f);
            GLES20.glClear(GLES20.GL_COLOR_BUFFER_BIT);
            GLES20.glClearColor(cc[0], cc[1], cc[2], cc[3]);
        }
        GLES20.glActiveTexture(GLES20.GL_TEXTURE0);
        GLES20.glBindTexture(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, oesTex);
        GLES20.glUniform1i(uSampler, 0);
        // sAlpha SEMPRE aponta para a unidade 1: dois samplers de tipos diferentes na mesma
        // unidade dao GL_INVALID_OPERATION no draw
        GLES20.glUniform1i(uAlphaSampler, 1);
        GLES20.glUniform1f(uUseAlpha, useAlpha ? 1f : 0f);
        GLES20.glUniformMatrix4fv(uMatrix, 1, false, stMatrix, 0);

        GLES20.glBindBuffer(GLES20.GL_ARRAY_BUFFER, 0);
        quad.position(0);
        GLES20.glVertexAttribPointer(aPos, 2, GLES20.GL_FLOAT, false, 16, quad);
        GLES20.glEnableVertexAttribArray(aPos);
        quad.position(2);
        GLES20.glVertexAttribPointer(aTex, 2, GLES20.GL_FLOAT, false, 16, quad);
        GLES20.glEnableVertexAttribArray(aTex);
        if (!waitAlpha) {
            GLES20.glDrawArrays(GLES20.GL_TRIANGLE_STRIP, 0, 4);
            probeFbo();
        }

        // restaura o estado que o renderer do jogo tinha
        if (!posWas) GLES20.glDisableVertexAttribArray(aPos);
        if (!texWas) GLES20.glDisableVertexAttribArray(aTex);
        if (blend)   GLES20.glEnable(GLES20.GL_BLEND);
        if (depth)   GLES20.glEnable(GLES20.GL_DEPTH_TEST);
        if (scissor) GLES20.glEnable(GLES20.GL_SCISSOR_TEST);
        if (cull)    GLES20.glEnable(GLES20.GL_CULL_FACE);
        GLES20.glBindBuffer(GLES20.GL_ARRAY_BUFFER, prevArr);
        GLES20.glActiveTexture(GLES20.GL_TEXTURE1);
        GLES20.glBindTexture(GLES20.GL_TEXTURE_2D, prevTex1);
        GLES20.glActiveTexture(GLES20.GL_TEXTURE0);
        GLES20.glBindTexture(GLES20.GL_TEXTURE_2D, prevTex2d);
        GLES20.glActiveTexture(prevActive);
        GLES20.glUseProgram(prevProg);
        GLES20.glBindFramebuffer(GLES20.GL_FRAMEBUFFER, prevFbo);
        GLES20.glViewport(vp[0], vp[1], vp[2], vp[3]);
    }

    // ----------------------------------------------------------------- alpha

    /**
     * Escolhe o frame de alpha que casa com a posicao atual do MediaPlayer e, se for novo,
     * envia para a textura do alpha (unidade 1). Deixa a unidade ativa em TEXTURE1.
     * @return true se ha alpha valido para usar neste frame.
     */
    /**
     * Numero do frame de alpha a usar agora. Base: contagem de frames de cor exibidos (exata, sem
     * jitter). A posicao do player so serve de rede de seguranca: se a mediana de 15 amostras
     * discordar por 2+ frames (MediaPlayer descartou frames, loop com soluco...), corrige.
     */
    private long alphaTarget(AlphaDecoder a, long posUs) {
        long target = Math.max(0L, colorOrd);
        int cnt = a.frameCount();
        if (cnt > 1) {
            int posIdx = a.indexAt(posUs);
            int diff = posIdx - (int) (target % cnt);
            if (diff > cnt / 2) diff -= cnt; else if (diff < -cnt / 2) diff += cnt;
            if (diff < stDmin) stDmin = diff;
            if (diff > stDmax) stDmax = diff;
            if (ordLogLeft > 0) {
                ordLogLeft--;
                VideoLog.log("tex=" + targetTexId + " sync: ord=" + colorOrd + " idxPos=" + posIdx + " dif=" + diff);
            }
            ordDiffs[ordDn++] = diff;
            if (ordDn == ordDiffs.length) {
                ordDn = 0;
                int[] c = ordDiffs.clone();
                java.util.Arrays.sort(c);
                int med = c[c.length / 2];
                if (Math.abs(med) >= 2) {
                    colorOrd = Math.max(0L, colorOrd + med);
                    target = Math.max(0L, colorOrd);
                    VideoLog.log("tex=" + targetTexId + " ressincroniza alpha: " + (med > 0 ? "+" : "") + med + " frames");
                }
            }
        }
        return target;
    }

    private boolean updateAlpha() {
        AlphaDecoder a = alpha;
        if (a == null || a.isFailed()) return false;
        MediaPlayer p = player;
        if (p == null) return alphaValid;

        long posUs;
        try {
            posUs = p.getCurrentPosition() * 1000L + ALPHA_OFFSET_US;
        } catch (Throwable t) {
            return alphaValid;
        }

        if (lastPosLog >= 0 && posUs + 300000L < lastPosLog) {
            VideoLog.log("tex=" + targetTexId + " loop: pos " + (lastPosLog / 1000) + "->" + (posUs / 1000) + "ms");
        }
        lastPosLog = posUs;
        stPos = posUs;
        long target = alphaTarget(a, posUs);
        AlphaDecoder.Frame f = a.pickAbs(target);
        if (f != null) {
            stUp++;
            lastMean = AlphaDecoder.meanAlpha(f);
            if (lastMean < 3) stBlank++;
            try {
                uploadAlpha(f);
                alphaValid = true;
            } catch (Throwable t) {
                Log.e(TAG, "upload do alpha falhou: " + t);
                alphaValid = false;
            } finally {
                a.recycle(f);
            }
        }
        return alphaValid;
    }

    private void uploadAlpha(AlphaDecoder.Frame f) {
        int[] i = new int[1];
        GLES20.glActiveTexture(GLES20.GL_TEXTURE1);
        GLES20.glBindTexture(GLES20.GL_TEXTURE_2D, alphaTex);
        GLES20.glGetIntegerv(GLES20.GL_UNPACK_ALIGNMENT, i, 0);
        int prevAlign = i[0];
        GLES20.glPixelStorei(GLES20.GL_UNPACK_ALIGNMENT, 1); // linhas de w bytes, sem padding
        f.buf.position(0);
        if (f.w != alphaW || f.h != alphaH) {
            GLES20.glTexImage2D(GLES20.GL_TEXTURE_2D, 0, GLES20.GL_LUMINANCE, f.w, f.h, 0,
                    GLES20.GL_LUMINANCE, GLES20.GL_UNSIGNED_BYTE, f.buf);
            alphaW = f.w;
            alphaH = f.h;
        } else {
            GLES20.glTexSubImage2D(GLES20.GL_TEXTURE_2D, 0, 0, 0, f.w, f.h,
                    GLES20.GL_LUMINANCE, GLES20.GL_UNSIGNED_BYTE, f.buf);
        }
        GLES20.glPixelStorei(GLES20.GL_UNPACK_ALIGNMENT, prevAlign);
    }

    // --------------------------------------------------------------- release

    /**
     * @param glValid true = contexto GL atual e valido (apaga ids GL);
     *                false = contexto foi perdido (so libera o lado Java/MediaPlayer).
     */
    void release(boolean glValid) {
        if (released) return;
        released = true;
        ALL.remove(this);
        VideoLog.log("tex=" + targetTexId + " release glValid=" + glValid);
        VideoLog.flush();
        try {
            if (player != null) {
                try { player.stop(); } catch (Throwable ignored) {}
                player.release();
            }
        } catch (Throwable ignored) {}
        player = null;
        if (targetTexId != 0) { ALPHA_TEXTURES.remove(targetTexId); targetTexId = 0; }
        try { if (alpha != null) alpha.release(); } catch (Throwable ignored) {}
        alpha = null;
        alphaValid = false;
        try { if (surface != null) surface.release(); } catch (Throwable ignored) {}
        surface = null;
        try { if (surfaceTexture != null) surfaceTexture.release(); } catch (Throwable ignored) {}
        surfaceTexture = null;
        if (glValid) {
            try {
                int[] a = new int[1];
                if (oesTex != 0) { a[0] = oesTex; GLES20.glDeleteTextures(1, a, 0); }
                if (alphaTex != 0) { a[0] = alphaTex; GLES20.glDeleteTextures(1, a, 0); }
                if (fbo != 0)    { a[0] = fbo;    GLES20.glDeleteFramebuffers(1, a, 0); }
                if (program != 0) GLES20.glDeleteProgram(program);
            } catch (Throwable ignored) {}
        }
        oesTex = 0; fbo = 0; program = 0; alphaTex = 0; alphaW = 0; alphaH = 0;
    }

    // ---------------------------------------------------------------- shader

    private static int buildProgram() {
        int vs = compile(GLES20.GL_VERTEX_SHADER, VERTEX);
        int fs = compile(GLES20.GL_FRAGMENT_SHADER, FRAGMENT);
        if (vs == 0 || fs == 0) return 0;
        int p = GLES20.glCreateProgram();
        GLES20.glAttachShader(p, vs);
        GLES20.glAttachShader(p, fs);
        GLES20.glLinkProgram(p);
        int[] ok = new int[1];
        GLES20.glGetProgramiv(p, GLES20.GL_LINK_STATUS, ok, 0);
        GLES20.glDeleteShader(vs);
        GLES20.glDeleteShader(fs);
        if (ok[0] == 0) {
            Log.e(TAG, "link: " + GLES20.glGetProgramInfoLog(p));
            GLES20.glDeleteProgram(p);
            return 0;
        }
        return p;
    }

    private static int compile(int type, String src) {
        int sh = GLES20.glCreateShader(type);
        GLES20.glShaderSource(sh, src);
        GLES20.glCompileShader(sh);
        int[] ok = new int[1];
        GLES20.glGetShaderiv(sh, GLES20.GL_COMPILE_STATUS, ok, 0);
        if (ok[0] == 0) {
            Log.e(TAG, "shader: " + GLES20.glGetShaderInfoLog(sh));
            GLES20.glDeleteShader(sh);
            return 0;
        }
        return sh;
    }
}
