package com.gdgohan.tapbattle.apk;

import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.opengl.GLES20;
import android.opengl.GLUtils;
import android.os.Build;
import android.util.Log;
import javax.microedition.khronos.opengles.GL10;
import javax.microedition.khronos.opengles.GL20;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class AndroidGLTexture {
    private static final String TAG = "AndroidGLTexture";

    // -- Registro global de instancias vivas (BUGFIX ES2.0 / perda de contexto) --
    // Quando o contexto EGL morre, TODOS os IDs de textura viram lixo.
    // invalidateAll() zera os IDs SEM chamar glDeleteTextures (deletar um ID velho
    // no contexto novo apagaria uma textura recem-criada que reutilizou o numero).
    private static final ArrayList<java.lang.ref.WeakReference<AndroidGLTexture>> _registry =
            new ArrayList<java.lang.ref.WeakReference<AndroidGLTexture>>();

    public static void invalidateAll() {
        synchronized (_registry) {
            for (int i = _registry.size() - 1; i >= 0; i--) {
                AndroidGLTexture t = _registry.get(i).get();
                if (t == null) {
                    _registry.remove(i); // instancia coletada pelo GC
                } else {
                    // video: o SurfaceTexture/FBO pertenciam ao contexto morto -> solta so o lado Java
                    if (t.video != null) {
                        t.video.release(false);
                        t.video = null;
                        t.isVideo = false;
                    }
                    if (t.tex != null) {
                        t.tex[0] = 0; // ID pertencia ao contexto morto
                        // width/height sao mantidos ate a recarga repor os pixels.
                    }
                }
            }
        }
    }

    /** Video (mp4/webm) como textura exige MediaPlayer.setSurface (API 14). Abaixo disso, retorna false e nao quebra. */
    public static boolean isVideoSupported() {
        return Build.VERSION.SDK_INT >= 14 && AndroidGLRender.isDeviceSupportGLES2(); // SurfaceTexture/FBO: so ES 2.0
    }

    int height = 0;
    int[] tex;
    int width = 0;
    public ImageDecoder decoder;
    private int currentLoop = 0;
    private boolean isGif = false;
    private boolean isApng = false;
    private boolean isVideo = false;
    private VideoTexture video = null;
    /** Marcado quando o jogo pede a imagem (GetImage) para desenhar; lido uma vez por quadro. */
    private volatile boolean usedThisFrame = false;
    private long lastFrameTime = 0;
    private int currentFrame = 0;
    private boolean textureCreated = false;
    private int loopCount = 0;
    private ImageDecoder.APNG apng;
    private boolean isSmooth = true;

    private List<byte[]> apngFrames;
    private List<Integer> apngDelays;
    private int apngIndex = 0;

    public boolean isGIF() { return isGif; }

    public boolean isAPNG() { return isApng; }

    public boolean isVideo() { return isVideo; }

    public AndroidGLTexture(GL10 gl, String assetFileName) throws IOException {
        synchronized (_registry) {
            _registry.add(new java.lang.ref.WeakReference<AndroidGLTexture>(this));
        }
        InputStream is = null;
        try {
            // abre arquivo do AndroidData (ou assets)
            File f = AndroidData.getFile(Utility.activ, "models/" + assetFileName);
            is = new FileInputStream(f);

            // le todo o conteudo
            byte[] data = new byte[(int) f.length()];
            int read, offset = 0;
            while (offset < data.length && (read = is.read(data, offset, data.length - offset)) != -1) {
                offset += read;
            }

            if (offset != data.length) throw new IOException("Nao foi possivel ler todo o arquivo");

            int kind = FormatDetector.detect(data, 0, data.length);
            if (kind == FormatDetector.GIF) {
                initGIF(gl, data, 0, data.length, true, ImageDecoder.getGifLoopCount(data));
            } else if (kind == FormatDetector.APNG) {
                initAPNG(gl, data, 0, data.length, true);
                updateAPNGFrame(gl); // carrega primeiro frame
            } else if (FormatDetector.isVideo(kind)) {
                initVideo(gl, data, 0, data.length, kind, true);
            } else {
                // textura normal
                Bitmap bitmap = BitmapFactory.decodeByteArray(data, 0, data.length);
                if (this.tex == null) this.tex = new int[1];
                this.tex[0] = 0;
                loadTexture(gl, bitmap, true);
            }
        } finally {
            if (is != null) is.close();
        }
    }

    // ------------------------------------------------------------------ GIF

    private boolean initGIF(GL10 gl, byte[] bArr, int offset, int length, boolean smooth, int loopCount) {
        try {
            decoder = new ImageDecoder(bArr, offset, length);

            if (decoder == null || decoder.getFrameCount() == 0) {
                isGif = false;
                return isGif;
            }

            this.loopCount = loopCount;
            currentLoop = 0;

            Bitmap firstFrame = decoder.getFrame(0);
            if (firstFrame == null) return false;

            isSmooth = smooth;

            textureCreated = loadTexture(gl, firstFrame, smooth);
            if (textureCreated && Utility.GIFtex != null) Utility.GIFtex.add(this);

            return textureCreated;
        } catch (Exception e) {
            Log.e(TAG, "initGIF error: " + e);
            return false;
        }
    }

    public void updateGIFFrame(GL10 gl) {
        if (gl == null) return; // sem contexto neste instante: tenta de novo no proximo frame (nao mata o GIF)
        if (!isGif || decoder == null || !textureCreated ||
            decoder.getFrameCount() == 0) {
            isGif = false;
            return;
        }

        long now = System.currentTimeMillis();
        int delay = decoder.getDelay(decoder.getCurrentFrameIndex());

        if (now - lastFrameTime < delay) return;

        lastFrameTime = now;

        try {
            Bitmap frame = decoder.nextFrame();
            if (frame == null) {
                isGif = false;
                return;
            }

            if (decoder.getCurrentFrameIndex() == 0) {
                currentLoop++;
                if (loopCount > 0 && currentLoop >= loopCount) {
                    isGif = false;
                    return;
                }
            }

            if (this.tex == null) this.tex = new int[1];

            textureCreated = uploadFrame(gl, frame, isSmooth);
        } catch (Exception e) {
            Log.e(TAG, "UpdateGIFFrame error: " + e);
            Utility.showToast("UpdateGIFFrame error: " + e.getMessage());
        }
    }

    // ----------------------------------------------------------------- APNG

    private boolean initAPNG(GL10 gl, byte[] bArr, int offset, int length, boolean smooth) {
        try {
            byte[] data = new byte[length];
            System.arraycopy(bArr, offset, data, 0, length);

            ImageDecoder.APNG apng = ImageDecoder.parse(data);
            if (apng == null || apng.frames2.isEmpty()) {
                isApng = false;
                return isApng;
            }

            apngFrames = ImageDecoder.extractAllFrames(apng);
            apngDelays = new ArrayList<>();

            for (ImageDecoder.APNGFrame frame : apng.frames2) {
                apngDelays.add(frame.delay <= 0 ? 50 : frame.delay);
            }

            loopCount = apng.numPlays;
            currentLoop = 0;
            apngIndex = 0;

            Bitmap firstFrame = BitmapFactory.decodeByteArray(
                    apngFrames.get(0), 0, apngFrames.get(0).length);

            if (firstFrame == null) {
                isApng = false;
                return false;
            }

            isSmooth = smooth;
            textureCreated = loadTexture(gl, firstFrame, smooth);

            apngIndex++;

            if (textureCreated && Utility.GIFtex != null) Utility.GIFtex.add(this);

            return textureCreated;
        } catch (Exception e) {
            Log.e(TAG, "initAPNG error", e);
            return false;
        }
    }

    public void updateAPNGFrame(GL10 gl) {
        if (gl == null) return;
        if (!isApng || apngFrames == null || apngFrames.isEmpty() ||
            !textureCreated) {
            isApng = false;
            return;
        }

        long now = System.currentTimeMillis();
        if (apngIndex >= apngFrames.size() || apngIndex >= apngDelays.size()) {
            apngIndex = 0;
        }
        int delay = apngDelays.get(apngIndex);

        if (now - lastFrameTime < delay) {
            return;
        }

        lastFrameTime = now;

        byte[] frameData = apngFrames.get(apngIndex);

        Bitmap frame = BitmapFactory.decodeByteArray(frameData, 0, frameData.length);
        if (frame == null) {
            isApng = false;
            return;
        }

        if (this.tex == null) this.tex = new int[1];

        textureCreated = uploadFrame(gl, frame, isSmooth);

        apngIndex++;

        if (apngIndex >= apngFrames.size()) {
            apngIndex = 0;
            currentLoop++;

            if (loopCount != 0 && currentLoop >= loopCount) {
                isApng = false;
                return;
            }
        }
    }

    // ---------------------------------------------------------------- VIDEO

    /**
     * mp4/webm -> textura 2D normal atualizada a cada frame (ver VideoTexture).
     * Precisa rodar na thread GL. Em API < 14 retorna false sem tocar em nenhuma classe nova.
     */
    private boolean initVideo(GL10 gl, byte[] bArr, int offset, int length, int kind, boolean smooth) {
        if (!isVideoSupported()) {
            Log.w(TAG, "video (" + FormatDetector.name(kind) + ") exige API 14+, ignorado");
            return false;
        }
        try {
            if (this.tex == null) this.tex = new int[1];
            GLES20.glGenTextures(1, this.tex, 0);

            File cache = (Utility.activ != null) ? Utility.activ.getCacheDir() : null;
            VideoTexture v = VideoTexture.open(cache, bArr, offset, length,
                    FormatDetector.extension(kind), this.tex[0], smooth);
            if (v == null) {
                GLES20.glDeleteTextures(1, this.tex, 0);
                this.tex[0] = 0;
                return false;
            }

            this.video = v;
            this.width = v.getWidth();
            this.height = v.getHeight();
            this.isSmooth = smooth;
            this.isVideo = true;
            this.textureCreated = true;
            if (Utility.GIFtex != null) Utility.GIFtex.add(this);
            return true;
        } catch (Throwable t) {
            Log.e(TAG, "initVideo error: " + t);
            releaseVideo(true);
            return false;
        }
    }

    public void updateVideoFrame(GL10 gl) {
        if (gl == null) return;
        if (video == null) { isVideo = false; return; }
        // o video so toca enquanto o mpt esta desenhando esta imagem
        boolean used = usedThisFrame;
        usedThisFrame = false;
        video.setWanted(used);
        if (!video.update()) {
            // falhou: mantem o ultimo frame na textura e para de atualizar
            releaseVideo(true);
        }
    }

    public void pauseVideo()  { if (video != null) video.pause(); }
    public void resumeVideo() { if (video != null) video.resume(); }

    private void releaseVideo(boolean glValid) {
        if (video != null) {
            video.release(glValid);
            video = null;
        }
        isVideo = false;
    }

    // ------------------------------------------------------------- upload

    /**
     * Envia um novo frame (GIF/APNG) para a textura JA EXISTENTE, reaproveitando o id.
     * Se ainda nao ha textura (tex[0]==0, ex.: contexto GL perdido), cai no loadTexture normal.
     */
    private boolean uploadFrame(GL10 gl, Bitmap frame, boolean smooth) {
        if (frame == null) return false;
        if (this.tex == null) this.tex = new int[1];
        if (this.tex[0] != 0) {
            try {
                GL10 g = glFor(gl);
                if (g == null) return false;
                g.glBindTexture(GL10.GL_TEXTURE_2D, this.tex[0]);
                GLUtils.texImage2D(GL10.GL_TEXTURE_2D, 0, frame, 0);
                this.width = frame.getWidth();
                this.height = frame.getHeight();
                return true;
            } catch (Throwable t) {
                Log.e(TAG, "uploadFrame falhou: " + t);
                this.tex[0] = 0;
            }
        }
        return loadTexture(gl, frame, smooth);
    }

    public AndroidGLTexture() {
        this.tex = new int[1];
        this.tex[0] = 0;
        synchronized (_registry) {
            _registry.add(new java.lang.ref.WeakReference<AndroidGLTexture>(this));
        }
    }

    public boolean loadTexture(int i, int i2, int i3, int i4, boolean z) {
        if (touhouflowerstap.privData != null) {
            this.tex[0] = touhouflowerstap.privData.loadTexture(i, i2, -15, i3, i4, z);
            if (this.tex[0] != 0) {
                this.width = i3;
                this.height = i4;
                return true;
            }
            this.width = 0;
            this.height = 0;
        }
        return false;
    }

    /**
     * GL a usar nas operacoes de textura: o que o chamador passou (normalmente o adaptador GL20 em ES 2.0,
     * ou o GL10 real em ES 1.x). Fora do onDrawFrame o chamador pode passar null (gw.gl so existe durante o
     * frame); ai, havendo ES 2.0, usa-se um GL20 so para estas chamadas de textura, que nao dependem do
     * estado do adaptador (matrizes/luzes). Devolve null se nao ha GL utilizavel.
     */
    static GL10 glFor(GL10 gl) {
        if (gl != null) return gl;
        return AndroidGLRender.isDeviceSupportGLES2() ? new GL20() : null;
    }

    // GL10 mantido na assinatura para nao quebrar chamadores em TCBManajer/GameData.
    public void Dispose(GL10 gl10) {
        releaseVideo(true); // video: solta MediaPlayer/SurfaceTexture/FBO antes de apagar a textura
        try {
            if (this.tex[0] != 0) {
                GL10 g = glFor(gl10);
                if (g != null) g.glDeleteTextures(1, this.tex, 0);
            }
        } catch (Exception e) {
            Log.e(TAG, "Dispose: " + e);
        }
        this.tex[0] = 0;
        this.width = 0;
        this.height = 0;
        isGif = false;
        isApng = false;
        isVideo = false;
        textureCreated = false;
    }

    public int GetHeight() { return this.height; }
    public int GetImage() {
        if (video != null) usedThisFrame = true;
        return this.tex[0];
    }
    public int GetWidth() { return this.width; }

    // Usa o GL10 recebido (adaptador GL20 em ES 2.0, GL10 real em ES 1.x). As constantes de textura do GL10
    // tem os mesmos valores das do GLES20, entao o mesmo codigo serve para os dois.
    protected boolean loadTexture(GL10 gl10, Bitmap bitmap, boolean smooth) {
        if (bitmap == null) return false;
        this.width = bitmap.getWidth();
        this.height = bitmap.getHeight();

        GL10 g = glFor(gl10);
        if (g == null) {
            Log.e(TAG, "loadTexture: sem GL disponivel");
            return false;
        }

        try {
            g.glGenTextures(1, this.tex, 0);
            g.glBindTexture(GL10.GL_TEXTURE_2D, this.tex[0]);
            float filter = smooth ? GL10.GL_LINEAR : GL10.GL_NEAREST;
            g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_MIN_FILTER, filter);
            g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_MAG_FILTER, filter);
            g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_WRAP_S, GL10.GL_CLAMP_TO_EDGE);
            g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_WRAP_T, GL10.GL_CLAMP_TO_EDGE);
            // GL_MODULATE: no ES 1.x e o padrao do pipeline fixo; no ES 2.0 o shader do GL20/Graphics2D faz.
            GLUtils.texImage2D(GL10.GL_TEXTURE_2D, 0, bitmap, 0);
            return true;
        } catch (Throwable t) {
            Log.e(TAG, "loadTexture falhou: " + t);
            this.tex[0] = 0;
            return false;
        }
    }

    protected boolean loadTexture(GL10 gl10, byte[] bArr) {
        boolean ok;
        android.graphics.Bitmap bitmap = null;
        this.tex[0] = 0;
        try {
            bitmap = BitmapFactory.decodeByteArray(bArr, 0, bArr.length);
            ok = loadTexture(gl10, bitmap, true);
        } catch (Exception e) {
            Log.e(TAG, "loadTexture(byte[]): " + e);
            ok = false;
        } finally {
            if (bitmap != null) bitmap.recycle();
        }
        return ok;
    }

    private static String calculateBitmapHash(Bitmap bitmap) {
        ByteArrayOutputStream stream = new ByteArrayOutputStream();
        bitmap.compress(Bitmap.CompressFormat.PNG, 100, stream);
        byte[] byteArray = stream.toByteArray();
        return String.valueOf(Arrays.hashCode(byteArray));
    }

    private static String calculateHash(byte[] byteArray) {
        try {
            return String.valueOf(Arrays.hashCode(byteArray));
        } catch (Exception e) {
            e.printStackTrace();
        }
        return "";
    }

    /**
     * Ponto de entrada principal. A deteccao do formato e feita UMA vez, aqui, pelo FormatDetector:
     * GIF / APNG / video (mp4, webm) / imagem estatica (com paleta e sombra, como antes).
     */
    public boolean loadTexture(GL10 gl10, byte[] bArr, int i, int i2, boolean z, int chrId) {
        int kind = FormatDetector.detect(bArr, i, i2);
        if (kind == FormatDetector.GIF) {
            isGif = initGIF(gl10, bArr, i, i2, z, ImageDecoder.getGifLoopCount(bArr));
            isApng = false;
            return isGif;
        } else if (kind == FormatDetector.APNG) {
            isApng = initAPNG(gl10, bArr, i, i2, z);
            isGif = false;
            return isApng;
        } else if (FormatDetector.isVideo(kind)) {
            isGif = false;
            isApng = false;
            return initVideo(gl10, bArr, i, i2, kind, z);
        }
        boolean ok = false;
        android.graphics.Bitmap bitmap = null;
        this.tex[0] = 0;
        try {
            boolean z2 = Utility.loadPalette();
            String str = null;
            if (z2) str = Utility.loadPalette(Palette.slot.get(chrId), chrId, TCBManajer.LoadData[chrId]);
            if (!z2 || str == null || Palette.slot.get(chrId).equals("cancel")) return loadTexture(gl10, bArr, i, i2, z);
            if (str.isEmpty()) str = String.valueOf(chrId);
            File paletteDir = AndroidData.getFile(Utility.activ, "palettes/" + str);
            if (!paletteDir.exists()) paletteDir.mkdirs();
            byte[] data = new byte[i2];
            System.arraycopy(bArr, i, data, 0, i2);
            String id = calculateHash(data);
            if (id.isEmpty()) return loadTexture(gl10, bArr, i, i2, z);
            bitmap = IndexedImageHelper.loadWithPalette(
                    data,
                    paletteDir,
                    Integer.parseInt(id)
            );
            boolean shadow = ShadowBlob.reflectionMode() && (chrId == 3 || chrId == 4) && TCBManajer.PlayerYPos[chrId - 3] <= TCBManajer.PlayerYLimit[chrId - 3];
            if (shadow) bitmap = IndexedImageHelper.applyShadow(bitmap);
            ok = loadTexture(gl10, bitmap, z);
        } catch (Exception e) {
            Log.e(TAG, "loadTexture(byte[],...): " + e);
        } finally {
            if (bitmap != null) bitmap.recycle();
        }
        return ok;
    }

    public boolean loadTexture(GL10 gl10, byte[] bArr, int i, int i2, boolean z) {
        int kind = FormatDetector.detect(bArr, i, i2);
        if (kind == FormatDetector.GIF) {
            isGif = initGIF(gl10, bArr, i, i2, z, ImageDecoder.getGifLoopCount(bArr));
            isApng = false;
            return isGif;
        } else if (kind == FormatDetector.APNG) {
            isApng = initAPNG(gl10, bArr, i, i2, z);
            isGif = false;
            return isApng;
        } else if (FormatDetector.isVideo(kind)) {
            isGif = false;
            isApng = false;
            return initVideo(gl10, bArr, i, i2, kind, z);
        }
        boolean ok = false;
        android.graphics.Bitmap bitmap = null;
        this.tex[0] = 0;
        try {
            bitmap = BitmapFactory.decodeByteArray(bArr, i, i2);
            ok = loadTexture(gl10, bitmap, z);
        } catch (Exception e) {
            Log.e(TAG, "loadTexture(byte[],...): " + e);
        } finally {
            if (bitmap != null) bitmap.recycle();
        }
        return ok;
    }
}
