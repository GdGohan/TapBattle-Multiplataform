package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.util.Log;

import javax.microedition.khronos.opengles.GL10;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;
import android.os.Handler;
import android.os.Looper;
import java.util.concurrent.ExecutorService;

/**
 * Effects.java
 * Arquitetura clássica:
 * - load(): parse + textura
 * - update(): lógica + cálculo
 * - draw(): apenas desenha
 */
public final class Effects {

    private static final String TAG = "Effects";
    public static volatile int check;

    // =====================================================
    // DATA
    // =====================================================

    private static class EffectFrame {
        String imageName;
        int xoffset, yoffset;
        int duration;

        float xscale = 1f;
        float yscale = 1f;
        float angle = 0f;
        boolean vertflip, horzflip;

        int blendMode;
        int colorR = 255, colorG = 255, colorB = 255, colorA = 255;

        AndroidGLTexture texture;
        int textureId;
        int width, height;
        
        int[] localVertex = new int[10];
    }
    
    private static class EffectAnimation {
        ArrayList<EffectFrame> frames = new ArrayList<>();
        int loop = 1;

        int currentFrame;
        long lastFrameTime;
    }

    // =====================================================
    // STATE
    // =====================================================
    
    private static final ArrayList<EffectAnimation> animations = new ArrayList<>();
    private static final HashMap<String, AndroidGLTexture> textureCache = new HashMap<>();

    private static final float[] UV = {
            0f, 0f,
            0f, 1f,
            1f, 1f,
            0f, 0f,
            1f, 0f
    };

    public static boolean ready;

    // =====================================================
    // LOAD
    // =====================================================

    public static void load(GlobalWork gw, int backId) {
        unloadAll();

        try {
            Context ctx = (gw.context == null ? Utility.activ : gw.context);
            animations.addAll(parseXml(ctx, backId));
            if (!animations.isEmpty()) activeAnim = animations.get(0);
            createTextures(gw);
            precalcFrames();

            ready = !animations.isEmpty();

        } catch (Exception e) {
            Log.e(TAG, "load failed", e);
            ready = false;
        }
    }
    
    private static void precalcFrames() {
        for (EffectAnimation anim : animations) {
            for (EffectFrame f : anim.frames) {
    
                // calcula tamanho final
                int w = (int)(f.width * f.xscale);
                int h = (int)(f.height * f.yscale);
    
                // posição local (SEM câmera)
                int x0 = f.xoffset;
                int y0 = f.yoffset;
                int x1 = f.xoffset;
                int y1 = f.yoffset + h;
                int x2 = f.xoffset + w;
                int y2 = f.yoffset + h;
                int x3 = f.xoffset + w;
                int y3 = f.yoffset;
    
                // rotação (imutável, vem do XML)
                if (f.angle != 0f) {
                    double r = Math.toRadians(f.angle);
                    float cos = (float)Math.cos(r);
                    float sin = (float)Math.sin(r);
    
                    float px = f.xoffset + w * 0.5f;
                    float py = f.yoffset + h * 0.5f;
    
                    int[] ox = {x0, x1, x2, x3};
                    int[] oy = {y0, y1, y2, y3};
    
                    for (int i = 0; i < 4; i++) {
                        int rx = (int)(cos*(ox[i]-px) - sin*(oy[i]-py) + px);
                        int ry = (int)(sin*(ox[i]-px) + cos*(oy[i]-py) + py);
                        ox[i] = rx;
                        oy[i] = ry;
                    }
    
                    x0 = ox[0]; y0 = oy[0];
                    x1 = ox[1]; y1 = oy[1];
                    x2 = ox[2]; y2 = oy[2];
                    x3 = ox[3]; y3 = oy[3];
                }
    
                // salva vértices LOCAIS (imutáveis)
                f.localVertex = new int[10];
                GlobalWork gw = Utility.GetGlobalWork();
                int x = gw.iScreenDrawOffsetX - (f.width - 480);
                int y = gw.iScreenDrawOffsetY - (f.height - gw.iScreenScalHeight);
                f.localVertex[0] = x0 + x; 
                f.localVertex[1] = -y0 - y;
                f.localVertex[2] = x1 + x; 
                f.localVertex[3] = -y1 - y;
                f.localVertex[4] = x2 + x; 
                f.localVertex[5] = -y2 - y;
                f.localVertex[8] = x3 + x; 
                f.localVertex[9] = -y3 - y;
            }
        }
    }

    // =====================================================
    // UPDATE
    // =====================================================

    public static void run(final GlobalWork gw, final long now) {
        if (!ready) return;
        /*final Handler handler = new Handler(Looper.getMainLooper());
        ExecutorService executor = Executors.newSingleThreadExecutor();
        executor.execute(new Runnable() {
            @Override
            public void run() {
                handler.post(new Runnable() {
                    @Override
                    public void run() {*/
                        check ^= 1;
                        if (check == 1) {
                            update(now);
                            draw(gw, gw.gl);
                        }
                    /*}
                });
            }
        });*/
    }

    private static EffectAnimation activeAnim;
    private static EffectFrame runtimeFrame;
    
    public static boolean update(long now) {
        if (activeAnim == null || activeAnim.frames.isEmpty()) return false;
    
        EffectFrame f = activeAnim.frames.get(activeAnim.currentFrame);
    
        if (activeAnim.lastFrameTime == 0)
            activeAnim.lastFrameTime = now;
    
        if (now - activeAnim.lastFrameTime >= f.duration) {
            activeAnim.currentFrame++;
            activeAnim.lastFrameTime = now;
    
            if (activeAnim.currentFrame >= activeAnim.frames.size()) {
                if (activeAnim.loop == 1)
                    activeAnim.currentFrame = 0;
                else
                    activeAnim.currentFrame = activeAnim.frames.size() - 1;
            }
    
            runtimeFrame = activeAnim.frames.get(activeAnim.currentFrame);
            return true;
        }
        return false;
    }

    // =====================================================
    // DRAW (somente desenha)
    // =====================================================

    public static void draw(GlobalWork gw, GL10 gl) {
        if (ready) ready = !animations.isEmpty();
        
        if (!ready) return;

        Graphics2D g2d = Graphics2D.getInstance();

        if (runtimeFrame != null) {
            g2d.drawMode(gl, mapBlendMode(runtimeFrame.blendMode));
            g2d.setColor(gl, runtimeFrame.colorR, runtimeFrame.colorG, runtimeFrame.colorB, runtimeFrame.colorA);
            g2d.drawTexture(gl, runtimeFrame.textureId, runtimeFrame.localVertex, UV);
        }

        g2d.drawMode(gl, 0);
    }

    // =====================================================
    // PARSE
    // =====================================================

    private static ArrayList<EffectAnimation> parseXml(Context ctx, int backId) throws Exception {
        ArrayList<EffectAnimation> list = new ArrayList<>();
        String dir = "effects/Back" + Utility.InttoString(2, backId);
        File xml = AndroidData.getFile(ctx, dir + "/effects.xml");
        if (xml == null || !xml.exists()) return list;

        BufferedReader br = new BufferedReader(new FileReader(xml));
        String line;

        EffectAnimation anim = null;
        EffectFrame frame = null;

        while ((line = br.readLine()) != null) {
            line = line.trim();
            if (line.startsWith("<animation")) {
                anim = new EffectAnimation();
                String loop = findAttr(line, "loop");
                anim.loop = (loop != null ? Integer.parseInt(loop) : 1);
                list.add(anim);
            } else if (line.startsWith("<frame") && anim != null) {
                frame = new EffectFrame();
                frame.imageName = dir + "/" + findAttr(line, "image");
                frame.xoffset = parseInt(line, "xoffset", 0);
                frame.yoffset = parseInt(line, "yoffset", 0);
                frame.duration = parseInt(line, "duration", 1);
                anim.frames.add(frame);
            }
        }

        br.close();
        return list;
    }

    // =====================================================
    // TEXTURE
    // =====================================================

    private static void createTextures(GlobalWork gw) {
        for (EffectAnimation anim : animations) {
            for (EffectFrame f : anim.frames) {
                if (textureCache.containsKey(f.imageName)) {
                    AndroidGLTexture t = textureCache.get(f.imageName);
                    f.texture = t;
                    f.textureId = t.GetImage();
                    f.width = t.GetWidth();
                    f.height = t.GetHeight();
                    continue;
                }
                
                try {
                    byte[] data = Utility.readDataRaw(gw.context, f.imageName);
                    AndroidGLTexture tex = new AndroidGLTexture();
                    tex.loadTexture(gw.gl, data, 0, data.length, false);
                    f.texture = tex;
                    f.textureId = tex.GetImage();
                    f.width = tex.GetWidth();
                    f.height = tex.GetHeight();
                    textureCache.put(f.imageName, tex);
                } catch (Exception e) {
                }
            }
        }
    }

    // =====================================================
    // UTILS
    // =====================================================

    private static int mapBlendMode(int m) {
        return (m >= 0 && m <= 3) ? m : 0;
    }

    private static String findAttr(String s, String a) {
        String k = a + "=\"";
        int i = s.indexOf(k);
        if (i < 0) return null;
        int e = s.indexOf('"', i + k.length());
        return s.substring(i + k.length(), e);
    }

    private static int parseInt(String s, String a, int d) {
        try {
            String v = findAttr(s, a);
            return v == null ? d : Integer.parseInt(v);
        } catch (Exception e) {
            return d;
        }
    }

    // =====================================================
    // CLEANUP
    // =====================================================

    public static void unloadAll() {
        textureCache.clear();
        animations.clear(); 
        activeAnim = null; 
        runtimeFrame = null;
        ready = false;
    }
}