package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Movie;
import android.graphics.Paint;
import android.graphics.Rect;
import android.os.Handler;
import android.os.Looper;
import android.os.SystemClock;
import android.view.Gravity;
import android.view.View;
import android.widget.FrameLayout;

/**
 * Loading animado (GIF/APNG) desenhado por uma View comum, acima da GLSurfaceView.
 * Anima na thread de UI, entao NAO congela quando a thread GL esta ocupada (FormCache, I/O, GC...).
 *
 *  - GIF  -> android.graphics.Movie (View em camada de software, que e o que o Movie exige)
 *  - APNG -> frames ja compostos pelo ImageDecoder do projeto
 *
 * Uso (thread GL):  if (LoadingOverlay.prepare(ctx, "loading.gif")) LoadingOverlay.show();  ...  LoadingOverlay.hide();
 * Posicao igual a do desenho em GL: imagem na escala do jogo (altura da tela = 320), colada no canto
 * inferior direito.
 */
public final class LoadingOverlay extends View {
    private static final Handler UI = new Handler(Looper.getMainLooper());
    private static LoadingOverlay inst;            // so a thread de UI mexe
    private static volatile boolean wanted;
    private static volatile Data pending;

    private static final class Data {
        Movie movie;
        int dur;
        Bitmap[] frames;
        int[] delays;
        int total;
        int w, h;
    }

    // ---- estado de exibicao (thread de UI) ----
    private Data d;
    private long t0;
    private final Paint paint = new Paint(Paint.FILTER_BITMAP_FLAG);
    private final Rect dst = new Rect();

    private LoadingOverlay(Context c) {
        super(c);
        setClickable(false);          // nao consome toque: o jogo continua recebendo
        setFocusable(false);
        setVisibility(GONE);
    }

    // =========================================================== API estatica

    /** Le e decodifica o arquivo (pode ser chamado de qualquer thread). false = nao e GIF/APNG valido. */
    public static boolean prepare(Context ctx, String name) {
        try {
            byte[] b = Utility.readLoadingFile(ctx, name);
            if (b == null || b.length < 8) return false;
            Data r = decode(b);
            if (r == null) return false;
            pending = r;
            return true;
        } catch (Throwable t) {
            LogUtil.log("LoadingOverlay.prepare: " + t);
            return false;
        }
    }

    /** Mostra a view (usa o que prepare() deixou pronto). */
    public static void show() {
        wanted = true;
        new Thread(new Runnable() {
            @Override
            public void run() {
                UI.post(new Runnable() {
                    @Override public void run() {
                        if (!wanted) return; // hide() chegou antes
                        try {
                            Context c = Utility.activ;
                            if (!(c instanceof Activity)) return;
                            Activity act = (Activity) c;
            
                            if (inst == null) {
                                FrameLayout.LayoutParams params = new FrameLayout.LayoutParams(
                                        FrameLayout.LayoutParams.MATCH_PARENT,
                                        FrameLayout.LayoutParams.MATCH_PARENT
                                );
                                params.gravity = Gravity.CENTER;
            
                                inst = new LoadingOverlay(act);
                                act.addContentView(inst, params);
                            }
            
                            Data nd = pending;
                            pending = null;
            
                            if (nd != null) inst.set(nd);
            
                            inst.setVisibility(VISIBLE);
                            inst.invalidate();
            
                        } catch (Throwable t) {
                            LogUtil.log("LoadingOverlay.show: " + t);
                        }
                    }
                });
            }
        }).start();
    }

    /** Esconde a view e solta o GIF/APNG. Barato quando ja esta escondida. */
    public static void hide() {
        if (!wanted && inst == null) return;
        wanted = false;
        UI.post(new Runnable() {
            @Override public void run() {
                if (inst != null) {
                    inst.setVisibility(GONE);
                    inst.set(null);
                }
            }
        });
    }

    /** Chamar no onDestroy da Activity. */
    public static void release() {
        wanted = false;
        pending = null;
        UI.post(new Runnable() {
            @Override public void run() {
                if (inst != null) inst.set(null);
                inst = null;
            }
        });
    }

    // =========================================================== decodificacao

    private static Data decode(byte[] b) {
        try {
            if (ImageDecoder.isGIF(b, 0, b.length)) {
                Movie m = Movie.decodeByteArray(b, 0, b.length);
                if (m == null || m.width() <= 0 || m.height() <= 0) return null;
                Data r = new Data();
                r.movie = m;
                r.dur = m.duration();
                r.w = m.width();
                r.h = m.height();
                return r;
            }
            if (ImageDecoder.isAPNG(b, 0, b.length)) {
                ImageDecoder dec = new ImageDecoder(b, 0, b.length);
                int n = dec.getFrameCount();
                if (n <= 0) return null;
                Data r = new Data();
                r.frames = new Bitmap[n];
                r.delays = new int[n];
                for (int i = 0; i < n; i++) {
                    Bitmap f = dec.getFrame(i);
                    if (f == null) return null;
                    int dl = dec.getDelay(i);
                    if (dl <= 0) dl = 100;
                    r.frames[i] = f;
                    r.delays[i] = dl;
                    r.total += dl;
                }
                r.w = r.frames[0].getWidth();
                r.h = r.frames[0].getHeight();
                return r;
            }
        } catch (Throwable t) {
            LogUtil.log("LoadingOverlay.decode: " + t);
        }
        return null;
    }

    // =========================================================== View

    private void set(Data nd) {
        d = nd;
        t0 = SystemClock.uptimeMillis();
        // Movie so desenha direito em camada de software; APNG (bitmaps) usa a aceleracao normal
        setLayerType(nd != null && nd.movie != null ? LAYER_TYPE_SOFTWARE : LAYER_TYPE_NONE, null);
    }

    @Override
    protected void onDraw(Canvas c) {
        final Data x = d;
        if (x == null) return;
        final int W = getWidth(), H = getHeight();
        if (H <= 0) return;
        final float s = H / 320f;                 // escala do jogo: a altura da tela vale 320 pixels logicos
        final int dw = Math.round(x.w * s), dh = Math.round(x.h * s);
        dst.set(
            (W - dw) / 2,
            (H - dh) / 2,
            (W + dw) / 2,
            (H + dh) / 2
        );
        final long t = SystemClock.uptimeMillis() - t0;

        if (x.movie != null) {
            x.movie.setTime(x.dur > 0 ? (int) (t % x.dur) : 0);
            c.save();
            c.translate(dst.left, dst.top);
            c.scale(dw / (float) x.w, dh / (float) x.h);
            x.movie.draw(c, 0, 0);
            c.restore();
            postInvalidateOnAnimation();
        } else {
            int i = 0;
            if (x.frames.length > 1 && x.total > 0) {
                long tt = t % x.total;
                while (i < x.frames.length - 1 && tt >= x.delays[i]) {
                    tt -= x.delays[i];
                    i++;
                }
                postInvalidateOnAnimation();
            }
            c.drawBitmap(x.frames[i], null, dst, paint);
        }
    }
}
