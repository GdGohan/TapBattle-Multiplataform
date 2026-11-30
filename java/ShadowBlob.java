package com.gdgohan.tapbattle.apk;

import android.graphics.Bitmap;
import android.graphics.Color;
import android.opengl.GLES20;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.util.Locale;

/**
 * Character Shadow: elipse escura no chão sob cada lutador. Encolhe e esmaece conforme ele sobe (pulo/voo).
 *
 * Config/NewShadow.dac (uma chave por linha, // comenta):
 *   useShadow=true            liga a sombra
 *   ShadowMode=blob           blob (padrão, elipse) | reflection (reflexo antigo, só com paleta)
 *   ShadowWidth=64            largura no chão (px lógicos 480x320)
 *   ShadowHeight=16           altura da elipse
 *   ShadowAlpha=110           opacidade 0..255
 *   ShadowYOffset=0           desloca a sombra para baixo (+) ou para cima (-)
 *   ShadowFadeDist=120        altura (px) em que a sombra chega no tamanho/opacidade mínimos
 *   ShadowMinScale=40         tamanho mínimo em % quando o lutador está no alto
 *   ShadowImage=Config/shadow.png   (opcional) imagem própria no lugar da elipse gerada
 *
 * O chão é PlayerYLimit; a altura do lutador é PlayerYPos - PlayerYLimit. A sombra é desenhada junto do primeiro
 * objeto do lutador no frame, ou seja, por baixo das peças dele.
 */
public final class ShadowBlob {

    private ShadowBlob() {
    }

    /** true entre o início da luta (init dos lutadores) e o fim dela. */
    public static volatile boolean battle = false;

    private static boolean loaded = false;
    private static boolean use = false;
    private static boolean reflection = false;
    private static int width = 64, height = 16, alpha = 110, yOffset = 0, fadeDist = 120, minScale = 40;
    private static String image = "";

    private static AndroidGLTexture tex = null;
    private static int texW = 64, texH = 32;
    private static int frame = 0;
    private static final int[] drawnFrame = {-1, -1};

    private static void load() {
        if (loaded) return;
        loaded = true;
        try {
            File f = Utility.getFile("Config/NewShadow.dac");
            if (!f.exists()) return;
            BufferedReader br = new BufferedReader(new FileReader(f));
            try {
                String line;
                while ((line = br.readLine()) != null) {
                    line = line.trim();
                    if (line.length() == 0 || line.startsWith("//") || line.startsWith(";") || line.startsWith("#")) continue;
                    int eq = line.indexOf('=');
                    if (eq < 0) continue;
                    String k = line.substring(0, eq).trim().toLowerCase(Locale.ROOT);
                    String v = line.substring(eq + 1).trim();
                    try {
                        if (k.equals("useshadow")) use = v.equalsIgnoreCase("true");
                        else if (k.equals("shadowmode")) reflection = v.equalsIgnoreCase("reflection");
                        else if (k.equals("shadowwidth")) width = Math.max(4, Integer.parseInt(v));
                        else if (k.equals("shadowheight")) height = Math.max(2, Integer.parseInt(v));
                        else if (k.equals("shadowalpha")) alpha = Math.max(0, Math.min(255, Integer.parseInt(v)));
                        else if (k.equals("shadowyoffset")) yOffset = Integer.parseInt(v);
                        else if (k.equals("shadowfadedist")) fadeDist = Math.max(1, Integer.parseInt(v));
                        else if (k.equals("shadowminscale")) minScale = Math.max(0, Math.min(100, Integer.parseInt(v)));
                        else if (k.equals("shadowimage")) image = v;
                    } catch (NumberFormatException ignored) {
                    }
                }
            } finally {
                br.close();
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    /** O reflexo antigo (IndexedImageHelper.applyShadow) só vale com ShadowMode=reflection. */
    public static boolean reflectionMode() {
        load();
        return use && reflection;
    }

    public static boolean enabled() {
        load();
        return use && !reflection;
    }

    /** Chamar uma vez por frame, no início do Draw(). */
    public static void newFrame() {
        frame++;
    }

    private static boolean texValid() {
        try {
            return tex != null && tex.GetImage() != 0
                    && (!AndroidGLRender.isDeviceSupportGLES2() || GLES20.glIsTexture(tex.GetImage())); // glIsTexture so no ES 2.0
        } catch (Throwable t) {
            return false;
        }
    }

    private static void ensureTexture(javax.microedition.khronos.opengles.GL10 gl) {
        if (texValid()) return;
        Bitmap bmp = null;
        if (image.length() > 0) {
            try {
                File f = Utility.getFile(image);
                if (f.exists()) bmp = android.graphics.BitmapFactory.decodeFile(f.getAbsolutePath());
            } catch (Throwable ignored) {
            }
        }
        if (bmp == null) bmp = makeEllipse(64, 32);
        texW = bmp.getWidth();
        texH = bmp.getHeight();
        tex = new AndroidGLTexture();
        tex.loadTexture(gl, bmp, true);
        bmp.recycle();
    }

    /** Elipse preta com borda suave (alfa vai de 1 no centro a 0 na borda). */
    private static Bitmap makeEllipse(int w, int h) {
        Bitmap b = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);
        float cx = (w - 1) / 2f, cy = (h - 1) / 2f;
        int[] px = new int[w * h];
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                float dx = (x - cx) / (w / 2f), dy = (y - cy) / (h / 2f);
                float r = (float) Math.sqrt(dx * dx + dy * dy);
                float a = r >= 1f ? 0f : (r < 0.55f ? 1f : (1f - r) / 0.45f);
                px[y * w + x] = Color.argb((int) (a * 255f), 0, 0, 0);
            }
        }
        b.setPixels(px, 0, w, 0, 0, w, h);
        return b;
    }

    /** Desenha a sombra do lutador p (0 ou 1) uma vez por frame. Chamar antes de desenhar o 1º objeto dele. */
    public static void draw(GlobalWork gw, int p) {
        if (p < 0 || p > 1 || !battle || !enabled() || drawnFrame[p] == frame) return;
        drawnFrame[p] = frame;
        try {
            if (TCBManajer.PlayerYLimit[p] == 0) return;
            ensureTexture(gw.gl);
            if (!texValid()) return;

            int air = (TCBManajer.PlayerYPos[p] - TCBManajer.PlayerYLimit[p]) >> 16;
            if (air < 0) air = 0;
            float t = Math.min(1f, air / (float) fadeDist);
            float k = 1f - t * (1f - minScale / 100f);

            int w = Math.max(2, (int) (width * k));
            int h = Math.max(1, (int) (height * k));
            int a = Math.max(0, Math.min(255, (int) (alpha * k)));

            int gx = ((TCBManajer.PlayerXPos[p] - TCBManajer.iBackXPos) >> 16) + gw.iScreenDrawOffsetX;
            int gy = ((TCBManajer.PlayerYLimit[p] - TCBManajer.iBackYPos) >> 16) + gw.iScreenDrawOffsetY + yOffset;

            Graphics2D g = Graphics2D.getInstance();
            g.drawMode(gw.gl, a >= 255 ? 3 : 0);
            g.setColorGl(gw.gl, 255, 255, 255, a);
            g.drawTexture(gw.gl, tex.GetImage(), gx - w / 2, gy - h / 2, w, h, 0f, 0f, 1f, 1f);
            g.setColorGl(gw.gl, 255, 255, 255, 255);
        } catch (Throwable t) {
            // sombra nunca pode derrubar o desenho da luta
        }
    }
}
