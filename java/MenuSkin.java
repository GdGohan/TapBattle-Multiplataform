package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.ColorFilter;
import android.graphics.LightingColorFilter;
import android.graphics.Paint;
import android.graphics.PixelFormat;
import android.graphics.Rect;
import android.graphics.drawable.Drawable;
import android.graphics.drawable.StateListDrawable;

import java.io.File;
import java.io.InputStream;
import java.util.HashMap;

/**
 * Sprites de interface do próprio jogo (Config/menu/*.png, recortados das folhas enviadas).
 * Procura primeiro na pasta de dados do jogo e depois nos assets; se o PNG não existir,
 * devolve null e o MenuKit usa o desenho procedural (nada quebra sem os arquivos).
 */
final class MenuSkin {
    private MenuSkin() {}

    private static final HashMap<String, Bitmap> CACHE = new HashMap<String, Bitmap>();
    private static final Bitmap MISSING = Bitmap.createBitmap(1, 1, Bitmap.Config.ALPHA_8);

    /** Margens fixas (esq, topo, dir, base) em pixels do sprite original; o miolo estica. */
    private static final HashMap<String, int[]> CAPS = new HashMap<String, int[]>();
    static {
        CAPS.put("panel", new int[]{16, 16, 16, 16});
        CAPS.put("plate_big", new int[]{26, 26, 26, 26});
        CAPS.put("chip_blue", new int[]{26, 0, 26, 0});
        CAPS.put("plate_cyan", new int[]{26, 0, 26, 0});
        CAPS.put("bar_blue", new int[]{26, 0, 26, 0});
        CAPS.put("bar_cyan", new int[]{26, 0, 26, 0});
        CAPS.put("bar_dark", new int[]{20, 0, 20, 0});
        CAPS.put("btn_green", new int[]{20, 0, 20, 0});
        CAPS.put("bar_slim", new int[]{16, 0, 16, 0});
        CAPS.put("plate_grey", new int[]{16, 0, 16, 0});
        CAPS.put("plate_outline", new int[]{18, 0, 18, 0});
        CAPS.put("bar_teal", new int[]{16, 0, 16, 0});
    }

    static synchronized Bitmap bitmap(Context c, String name) {
        Bitmap b = CACHE.get(name);
        if (b == null) {
            b = load(c, name);
            CACHE.put(name, b == null ? MISSING : b);
        }
        return b == MISSING ? null : b;
    }

    private static Bitmap load(Context c, String name) {
        try {
            File f = AndroidData.getFile(c, "Config/menu/" + name + ".png");
            if (f.isFile()) return BitmapFactory.decodeFile(f.getAbsolutePath());
        } catch (RuntimeException ignored) {
        }
        try {
            InputStream in = c.getAssets().open("menu/" + name + ".png");
            try {
                return BitmapFactory.decodeStream(in);
            } finally {
                in.close();
            }
        } catch (Exception ignored) {
            return null;
        }
    }

    static boolean has(Context c, String name) {
        return bitmap(c, name) != null;
    }

    /** Faixa/placa: altura do sprite se ajusta à altura da view (pontas mantêm a proporção). */
    static Drawable bar(Context c, String name) {
        Bitmap b = bitmap(c, name);
        return b == null ? null : new Slice(b, CAPS.get(name), 0f, null);
    }

    /** Painel: cantos em escala fixa ({@code scale} = pixels de tela por pixel do sprite). */
    static Drawable panel(Context c, String name, float scale) {
        Bitmap b = bitmap(c, name);
        return b == null ? null : new Slice(b, CAPS.get(name), scale, null);
    }

    /** Botão com estado pressionado (mais claro). Null se o sprite não existir. */
    static Drawable button(Context c, String name) {
        Bitmap b = bitmap(c, name);
        if (b == null) return null;
        int[] caps = CAPS.get(name);
        StateListDrawable s = new StateListDrawable();
        s.addState(new int[]{android.R.attr.state_pressed},
                new Slice(b, caps, 0f, new LightingColorFilter(0xFFFFFFFF, 0x00404040)));
        s.addState(new int[]{}, new Slice(b, caps, 0f, null));
        return s;
    }

    static final class Slice extends Drawable {
        private final Bitmap bmp;
        private final int capL, capT, capR, capB;
        private final float fixedScale; // 0 = ajustar pela altura
        private final Paint paint = new Paint(Paint.FILTER_BITMAP_FLAG | Paint.ANTI_ALIAS_FLAG);
        private final Rect src = new Rect();
        private final Rect dst = new Rect();

        Slice(Bitmap bmp, int[] caps, float fixedScale, ColorFilter filter) {
            this.bmp = bmp;
            int[] c = caps != null ? caps : new int[]{0, 0, 0, 0};
            this.capL = c[0];
            this.capT = c[1];
            this.capR = c[2];
            this.capB = c[3];
            this.fixedScale = fixedScale;
            paint.setColorFilter(filter);
        }

        @Override public void draw(Canvas cv) {
            Rect b = getBounds();
            if (b.width() <= 0 || b.height() <= 0) return;
            int w = bmp.getWidth(), h = bmp.getHeight();
            float s = fixedScale > 0f ? fixedScale : b.height() / (float) h;
            int l = Math.round(capL * s), r = Math.round(capR * s);
            int t = fixedScale > 0f ? Math.round(capT * s) : 0;
            int bt = fixedScale > 0f ? Math.round(capB * s) : 0;
            if (l + r > b.width()) { // espaço curto: encolhe as pontas proporcionalmente
                float k = b.width() / (float) (l + r);
                l = Math.round(l * k);
                r = Math.round(r * k);
            }
            if (t + bt > b.height()) {
                float k = b.height() / (float) (t + bt);
                t = Math.round(t * k);
                bt = Math.round(bt * k);
            }
            int[] sx = {0, capL, w - capR, w};
            int[] sy = {0, fixedScale > 0f ? capT : 0, fixedScale > 0f ? h - capB : h, h};
            int[] dx = {b.left, b.left + l, b.right - r, b.right};
            int[] dy = {b.top, b.top + t, b.bottom - bt, b.bottom};
            for (int iy = 0; iy < 3; iy++) {
                for (int ix = 0; ix < 3; ix++) {
                    if (sx[ix + 1] <= sx[ix] || sy[iy + 1] <= sy[iy]) continue;
                    if (dx[ix + 1] <= dx[ix] || dy[iy + 1] <= dy[iy]) continue;
                    src.set(sx[ix], sy[iy], sx[ix + 1], sy[iy + 1]);
                    dst.set(dx[ix], dy[iy], dx[ix + 1], dy[iy + 1]);
                    cv.drawBitmap(bmp, src, dst, paint);
                }
            }
        }

        @Override public void setAlpha(int a) { paint.setAlpha(a); }
        @Override public void setColorFilter(ColorFilter f) { paint.setColorFilter(f); }
        @Override public int getOpacity() { return PixelFormat.TRANSLUCENT; }
    }
}
