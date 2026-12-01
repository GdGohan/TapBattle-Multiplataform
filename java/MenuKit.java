package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.content.Context;
import android.content.ContextWrapper;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.ColorFilter;
import android.graphics.LinearGradient;
import android.graphics.Path;
import android.graphics.PixelFormat;
import android.graphics.RadialGradient;
import android.graphics.Rect;
import android.graphics.Shader;
import android.text.Layout;
import android.text.TextPaint;
import android.view.animation.DecelerateInterpolator;
import android.widget.LinearLayout;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Typeface;
import android.graphics.drawable.Drawable;
import android.widget.ImageView;
import android.graphics.drawable.GradientDrawable;
import android.graphics.drawable.StateListDrawable;
import android.media.MediaPlayer;
import android.os.Handler;
import android.os.Looper;
import android.util.DisplayMetrics;
import android.util.LruCache;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.TextView;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;
import java.util.Locale;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

/**
 * Peças compartilhadas pelos menus nativos do jogo (cenário, música, paleta, slot).
 *
 * Contexto importante:
 *  - O jogo roda numa thread própria (TCBManajer) e fica ESPERANDO o menu terminar.
 *    Quem pede o menu chama o método estático e depois espera o {@link Gate}.
 *  - Os menus são desenhados como overlay sobre a Activity (addContentView), e não como
 *    AlertDialog/Dialog, para não quebrar o modo imersivo/tela cheia do jogo.
 *  - A Activity manda as teclas para Utility.gamepad. Enquanto o overlay está aberto ele
 *    consome as teclas (navegação por D-pad/gamepad/controle de TV) e só repassa o KEY_UP
 *    para o gamepad, para não deixar nenhum botão "preso" como pressionado.
 */
final class MenuKit {
    private MenuKit() {}

    static final int ACCENT = 0xFFFFD84D;   // dourado dos títulos do jogo
    static final int BLUE = 0xFF4FE3FF;     // ciano do contorno das placas
    static final int GOLD = 0xFFFFD84D;
    static final int GREEN = 0xFF39FF14;    // verde neon (setas, seleção)
    static final int NAVY = 0xFF0B2F4A;
    static final int PANEL = 0xEE0B2F4A;

    private static Handler uiHandler;

    /** Handler da thread principal, criado só quando preciso (a classe não depende do Android ao carregar). */
    static synchronized Handler ui() {
        if (uiHandler == null) uiHandler = new Handler(Looper.getMainLooper());
        return uiHandler;
    }

    // ------------------------------------------------------------------ threads

    static void runOnUi(Runnable r) {
        if (Looper.myLooper() == Looper.getMainLooper()) r.run();
        else ui().post(r);
    }

    /**
     * Substitui os laços vazios "for (mshow2 = true; mshow2; mshow2 = X.mshow3) {}".
     * begin() é chamado de forma síncrona por quem pede o menu (antes de retornar),
     * end() quando o menu fecha. await() dorme em vez de queimar um núcleo da CPU.
     */
    static final class Gate {
        private boolean busy;

        synchronized void begin() { busy = true; }

        synchronized void end() {
            busy = false;
            notifyAll();
        }

        synchronized boolean isBusy() { return busy; }

        synchronized void await() {
            while (busy) {
                try {
                    wait(200);
                } catch (InterruptedException e) {
                    Thread.currentThread().interrupt();
                    return;
                }
            }
        }
    }

    // ------------------------------------------------------------------ textos / medidas

    /** Texto em PT-BR quando o aparelho está em português, senão inglês. */
    static String tr(String en, String pt) {
        return "pt".equals(Locale.getDefault().getLanguage()) ? pt : en;
    }

    static int dp(Context c, float v) {
        return Math.round(TypedValue.applyDimension(TypedValue.COMPLEX_UNIT_DIP, v,
                c.getResources().getDisplayMetrics()));
    }

    // ------------------------------------------------------------------ arquivos .dac

    /** Uma linha de um .dac no formato "TAG...:chave=rótulo|extra". */
    static final class Entry {
        final String key;
        final String label;
        final String extra;

        Entry(String key, String label, String extra) {
            this.key = key;
            this.label = label;
            this.extra = extra;
        }
    }

    /**
     * Interpreta uma linha como "$BACK_:0=Stage 1" ou "$SND_55:bgm_03=Test".
     * Linhas comentadas (//) e vazias são ignoradas. Retorna null se a linha não for da tag.
     * O "=rótulo" e o "|extra" são opcionais; sem rótulo, o próprio nome é exibido.
     */
    static Entry parseEntry(String line, String tag) {
        if (line == null) return null;
        String s = line.trim();
        if (s.length() == 0 || s.startsWith("//") || s.startsWith("#") || !s.startsWith(tag)) return null;
        int colon = s.indexOf(':');
        if (colon < 0) return null;
        String payload = s.substring(colon + 1).trim();
        String extra = "";
        int bar = payload.indexOf('|');
        if (bar >= 0) {
            extra = payload.substring(bar + 1).trim();
            payload = payload.substring(0, bar).trim();
        }
        String key = payload;
        String label = payload;
        int eq = payload.indexOf('=');
        if (eq >= 0) {
            key = payload.substring(0, eq).trim();
            label = payload.substring(eq + 1).trim();
            if (label.length() == 0) label = key;
        }
        if (key.length() == 0) return null;
        return new Entry(key, label, extra);
    }

    static List<Entry> readEntries(File file, String tag) {
        List<Entry> out = new ArrayList<Entry>();
        if (file == null || !file.isFile()) return out; // arquivo opcional ausente: lista vazia
        BufferedReader br = null;
        try {
            br = new BufferedReader(new FileReader(file));
            String line;
            while ((line = br.readLine()) != null) {
                Entry e = parseEntry(line, tag);
                if (e != null) out.add(e);
            }
        } catch (IOException e) {
            e.printStackTrace();
        } finally {
            if (br != null) try { br.close(); } catch (IOException ignored) {}
        }
        return out;
    }

    // ------------------------------------------------------------------ som de interface

    /** Toca um efeito curto e libera o MediaPlayer no fim (o código antigo vazava um por clique). */
    static void playSound(Context ctx, String fileName) {
        try {
            File f = AndroidData.getFile(ctx, fileName);
            if (!f.exists()) return;
            final MediaPlayer p = new MediaPlayer();
            p.setDataSource(f.getAbsolutePath());
            p.setOnPreparedListener(new MediaPlayer.OnPreparedListener() {
                @Override public void onPrepared(MediaPlayer mp) { mp.start(); }
            });
            p.setOnCompletionListener(new MediaPlayer.OnCompletionListener() {
                @Override public void onCompletion(MediaPlayer mp) { mp.release(); }
            });
            p.setOnErrorListener(new MediaPlayer.OnErrorListener() {
                @Override public boolean onError(MediaPlayer mp, int what, int extra) {
                    mp.release();
                    return true;
                }
            });
            p.prepareAsync();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    // ------------------------------------------------------------------ imagens

    private static final String[] IMAGE_EXT = {".png", ".jpg", ".jpeg", ".webp"};

    static boolean isImage(String name) {
        String n = name.toLowerCase(Locale.ROOT);
        for (String ext : IMAGE_EXT) if (n.endsWith(ext)) return true;
        return false;
    }

    static String baseName(String name) {
        int dot = name.lastIndexOf('.');
        return dot > 0 ? name.substring(0, dot) : name;
    }

    /** Ordem "natural": back2 vem antes de back10. listFiles() não garante ordem nenhuma. */
    static int naturalCompare(String a, String b) {
        int i = 0, j = 0;
        while (i < a.length() && j < b.length()) {
            char ca = a.charAt(i), cb = b.charAt(j);
            if (Character.isDigit(ca) && Character.isDigit(cb)) {
                int si = i, sj = j;
                while (i < a.length() && Character.isDigit(a.charAt(i))) i++;
                while (j < b.length() && Character.isDigit(b.charAt(j))) j++;
                String na = a.substring(si, i).replaceFirst("^0+(?=.)", "");
                String nb = b.substring(sj, j).replaceFirst("^0+(?=.)", "");
                if (na.length() != nb.length()) return na.length() < nb.length() ? -1 : 1;
                int c = na.compareTo(nb);
                if (c != 0) return c;
            } else {
                char la = Character.toLowerCase(ca), lb = Character.toLowerCase(cb);
                if (la != lb) return la < lb ? -1 : 1;
                i++;
                j++;
            }
        }
        return (a.length() - i) - (b.length() - j);
    }

    /** Imagens da pasta em ordem natural. Arquivos chamados "default" ficam de fora da lista. */
    static List<File> listImages(File dir) {
        List<File> out = new ArrayList<File>();
        if (dir == null || !dir.isDirectory()) return out;
        File[] files = dir.listFiles();
        if (files == null) return out;
        for (File f : files) {
            if (f.isFile() && isImage(f.getName()) && !"default".equalsIgnoreCase(baseName(f.getName()))) out.add(f);
        }
        Collections.sort(out, new Comparator<File>() {
            @Override public int compare(File x, File y) { return naturalCompare(x.getName(), y.getName()); }
        });
        return out;
    }

    /** Procura "nome.png/jpg/jpeg/webp" dentro da pasta (para imagens ligadas por nome). */
    static File findImage(File dir, String base) {
        if (dir == null || base == null || base.length() == 0) return null;
        for (String ext : IMAGE_EXT) {
            File f = new File(dir, base + ext);
            if (f.isFile()) return f;
        }
        return null;
    }

    /** Decodifica já reduzida para o tamanho da tela (evita estourar memória com imagens grandes). */
    static Bitmap decodeSampled(File f, int reqW, int reqH) {
        try {
            BitmapFactory.Options o = new BitmapFactory.Options();
            o.inJustDecodeBounds = true;
            BitmapFactory.decodeFile(f.getAbsolutePath(), o);
            int sample = 1;
            while (o.outWidth / (sample * 2) >= reqW && o.outHeight / (sample * 2) >= reqH) sample *= 2;
            o.inJustDecodeBounds = false;
            o.inSampleSize = sample;
            return BitmapFactory.decodeFile(f.getAbsolutePath(), o);
        } catch (OutOfMemoryError e) {
            return null;
        }
    }

    /** Decodifica em segundo plano, guarda as últimas imagens em cache e entrega na thread de UI. */
    static final class ImageLoader {
        interface Callback { void onLoaded(File file, Bitmap bitmap); }

        private final int w, h;
        private final LruCache<String, Bitmap> cache;
        private final ExecutorService pool = Executors.newSingleThreadExecutor();
        private volatile boolean closed;

        ImageLoader(Context c) {
            DisplayMetrics dm = c.getResources().getDisplayMetrics();
            w = Math.max(dm.widthPixels, dm.heightPixels);
            h = Math.min(dm.widthPixels, dm.heightPixels);
            int bytes = (int) Math.max(8L << 20, Runtime.getRuntime().maxMemory() / 10);
            cache = new LruCache<String, Bitmap>(bytes) {
                @Override protected int sizeOf(String key, Bitmap b) { return b.getByteCount(); }
            };
        }

        Bitmap peek(File f) { return f == null ? null : cache.get(f.getAbsolutePath()); }

        void load(final File f, final Callback cb) {
            if (f == null || closed) return;
            Bitmap hit = cache.get(f.getAbsolutePath());
            if (hit != null) {
                cb.onLoaded(f, hit);
                return;
            }
            pool.execute(new Runnable() {
                @Override public void run() {
                    final Bitmap b = decodeInto(f);
                    if (b == null || closed) return;
                    ui().post(new Runnable() {
                        @Override public void run() { if (!closed) cb.onLoaded(f, b); }
                    });
                }
            });
        }

        void prefetch(final File f) {
            if (f == null || closed || cache.get(f.getAbsolutePath()) != null) return;
            pool.execute(new Runnable() {
                @Override public void run() { if (!closed) decodeInto(f); }
            });
        }

        private Bitmap decodeInto(File f) {
            Bitmap b = decodeSampled(f, w, h);
            if (b != null) cache.put(f.getAbsolutePath(), b);
            return b;
        }

        void close() {
            closed = true;
            pool.shutdownNow();
            cache.evictAll();
        }
    }

    /** Fundo em tela cheia com troca suave (crossfade) entre duas imagens. */
    static final class Backdrop {
        private final ImageView back, front;

        Backdrop(Context c, FrameLayout parent) {
            back = fullImage(c);
            front = fullImage(c);
            parent.addView(back);
            parent.addView(front);
        }

        private static ImageView fullImage(Context c) {
            ImageView v = new ImageView(c);
            v.setScaleType(ImageView.ScaleType.CENTER_CROP);
            v.setLayoutParams(new FrameLayout.LayoutParams(
                    FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.MATCH_PARENT));
            return v;
        }

        void show(Drawable d, boolean animate) {
            front.animate().cancel();
            if (animate && back.getDrawable() != null) {
                front.setImageDrawable(back.getDrawable());
                front.setAlpha(1f);
                back.setImageDrawable(d);
                front.animate().alpha(0f).setDuration(180).start();
            } else {
                front.setImageDrawable(null);
                back.setImageDrawable(d);
            }
        }

        void stop() { front.animate().cancel(); }
    }

    // ------------------------------------------------------------------ navegação (teclado / gamepad / TV)

    interface Nav {
        void onLeft();
        void onRight();
        void onUp();
        void onDown();
        void onConfirm();
        void onCancel();
    }

    static class NavAdapter implements Nav {
        @Override public void onLeft() {}
        @Override public void onRight() {}
        @Override public void onUp() {}
        @Override public void onDown() {}
        @Override public void onConfirm() {}
        @Override public void onCancel() {}
    }

    // ------------------------------------------------------------------ overlay

    static Activity activityOf(Context c) {
        while (c instanceof ContextWrapper) {
            if (c instanceof Activity) return (Activity) c;
            c = ((ContextWrapper) c).getBaseContext();
        }
        return null;
    }

    /** Camada em tela cheia sobre a Activity do jogo, com tratamento de teclas e do direcional analógico. */
    static final class Overlay {
        final Activity activity;
        final FrameLayout root;
        private boolean shown;

        /** Retorna null se não houver Activity utilizável (nesse caso o menu deve simplesmente terminar). */
        static Overlay create(Context ctx, final Nav nav) {
            Activity a = activityOf(ctx);
            if (a == null || a.isFinishing()) return null;
            return new Overlay(a, nav);
        }

        private Overlay(Activity a, final Nav nav) {
            activity = a;
            root = new FrameLayout(a);
            root.setBackgroundColor(Color.BLACK);
            root.setClickable(true); // não deixa o toque "vazar" para o jogo atrás
            root.setFocusable(true);
            root.setFocusableInTouchMode(true);
            root.setDescendantFocusability(ViewGroup.FOCUS_BLOCK_DESCENDANTS);

            root.setOnKeyListener(new View.OnKeyListener() {
                @Override public boolean onKey(View v, int keyCode, KeyEvent e) {
                    if (keyCode == KeyEvent.KEYCODE_VOLUME_UP || keyCode == KeyEvent.KEYCODE_VOLUME_DOWN
                            || keyCode == KeyEvent.KEYCODE_VOLUME_MUTE) return false;
                    if (e.getAction() == KeyEvent.ACTION_UP) {
                        // solta a tecla no gamepad do jogo (ele pode ter sido apertada antes do menu abrir)
                        try { Utility.gamepad.onKeyUp(keyCode, e); } catch (Throwable ignored) {}
                        if (isCancel(keyCode)) nav.onCancel();
                        return true;
                    }
                    if (e.getAction() != KeyEvent.ACTION_DOWN) return true;
                    switch (keyCode) {
                        case KeyEvent.KEYCODE_DPAD_LEFT:
                        case KeyEvent.KEYCODE_BUTTON_L1:  nav.onLeft();  break;
                        case KeyEvent.KEYCODE_DPAD_RIGHT:
                        case KeyEvent.KEYCODE_BUTTON_R1:  nav.onRight(); break;
                        case KeyEvent.KEYCODE_DPAD_UP:    nav.onUp();    break;
                        case KeyEvent.KEYCODE_DPAD_DOWN:  nav.onDown();  break;
                        case KeyEvent.KEYCODE_DPAD_CENTER:
                        case KeyEvent.KEYCODE_ENTER:
                        case KeyEvent.KEYCODE_NUMPAD_ENTER:
                        case KeyEvent.KEYCODE_BUTTON_A:
                            if (e.getRepeatCount() == 0) nav.onConfirm();
                            break;
                        default: break;
                    }
                    return true;
                }
            });

            // Alguns controles mandam o direcional como eixo (HAT) ou analógico em vez de tecla.
            root.setOnGenericMotionListener(new View.OnGenericMotionListener() {
                private int lastH, lastV;
                @Override public boolean onGenericMotion(View v, MotionEvent ev) {
                    if ((ev.getSource() & InputDevice.SOURCE_JOYSTICK) == 0
                            || ev.getAction() != MotionEvent.ACTION_MOVE) return false;
                    float x = ev.getAxisValue(MotionEvent.AXIS_HAT_X);
                    float y = ev.getAxisValue(MotionEvent.AXIS_HAT_Y);
                    if (x == 0f) x = ev.getAxisValue(MotionEvent.AXIS_X);
                    if (y == 0f) y = ev.getAxisValue(MotionEvent.AXIS_Y);
                    int hh = x < -0.6f ? -1 : (x > 0.6f ? 1 : 0);
                    int vv = y < -0.6f ? -1 : (y > 0.6f ? 1 : 0);
                    if (hh != lastH) { lastH = hh; if (hh < 0) nav.onLeft(); else if (hh > 0) nav.onRight(); }
                    if (vv != lastV) { lastV = vv; if (vv < 0) nav.onUp(); else if (vv > 0) nav.onDown(); }
                    return true;
                }
            });
        }

        private static boolean isCancel(int k) {
            return k == KeyEvent.KEYCODE_BACK || k == KeyEvent.KEYCODE_ESCAPE || k == KeyEvent.KEYCODE_BUTTON_B;
        }

        void show() {
            if (shown) return;
            shown = true;
            activity.addContentView(root, new ViewGroup.LayoutParams(
                    ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
            root.requestFocus();
            root.post(new Runnable() {
                @Override public void run() { root.requestFocus(); }
            });
        }

        void dismiss() {
            if (!shown) return;
            shown = false;
            ViewGroup parent = (ViewGroup) root.getParent();
            if (parent != null) parent.removeView(root);
        }
    }

    // ------------------------------------------------------------------ visual (estilo do jogo)
    // Referência: telas do jogo — fundo de grade verde, placas azuis com pontas, borda prateada +
    // brilho ciano, títulos dourados com contorno escuro, setas « » verdes neon.

    private static Typeface titleFace;

    static synchronized Typeface titleFont() {
        if (titleFace == null) {
            try {
                titleFace = Typeface.create("sans-serif-black", Typeface.ITALIC);
            } catch (Throwable t) {
                titleFace = Typeface.create(Typeface.DEFAULT, Typeface.BOLD_ITALIC);
            }
        }
        return titleFace;
    }

    static GradientDrawable shape(int color, float radiusPx) {
        GradientDrawable g = new GradientDrawable();
        g.setColor(color);
        g.setCornerRadius(radiusPx);
        return g;
    }

    static Drawable pressable(int normal, int pressed, float radiusPx) {
        StateListDrawable s = new StateListDrawable();
        s.addState(new int[]{android.R.attr.state_pressed}, shape(pressed, radiusPx));
        s.addState(new int[]{}, shape(normal, radiusPx));
        return s;
    }

    /**
     * Placa do jogo: degradê vertical, contorno, brilho externo e (opcional) aro prateado.
     * Baixa (botões, barras) = pontas em seta dos dois lados; alta (painéis) = cantos chanfrados.
     */
    static final class Slant extends Drawable {
        private final Paint fill = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint line = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint glow = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint rim = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Path path = new Path();
        private final int top, bottom;
        private final float cut, strokePx;
        private final boolean hasRim;

        Slant(int top, int bottom, int stroke, float strokePx, float cutPx, int rimColor) {
            this.top = top;
            this.bottom = bottom;
            this.cut = cutPx;
            this.strokePx = strokePx;
            this.hasRim = rimColor != 0;
            line.setStyle(Paint.Style.STROKE);
            line.setColor(stroke);
            line.setStrokeWidth(strokePx);
            line.setStrokeJoin(Paint.Join.ROUND);
            glow.setStyle(Paint.Style.STROKE);
            glow.setColor((stroke & 0x00FFFFFF) | 0x55000000);
            glow.setStrokeWidth(strokePx * 3f);
            glow.setStrokeJoin(Paint.Join.ROUND);
            rim.setStyle(Paint.Style.STROKE);
            rim.setColor(rimColor);
            rim.setStrokeWidth(strokePx * 2.4f);
            rim.setStrokeJoin(Paint.Join.ROUND);
        }

        @Override protected void onBoundsChange(Rect b) {
            fill.setShader(new LinearGradient(0, b.top, 0, b.bottom, top, bottom, Shader.TileMode.CLAMP));
            float in = strokePx > 0f ? strokePx * 2f : 0f;
            float l = b.left + in, t = b.top + in, r = b.right - in, bt = b.bottom - in;
            float h = bt - t;
            float c = Math.min(cut, (r - l) / 3f);
            path.reset();
            if (h <= cut * 3.2f) { // baixa: pontas em seta
                float mid = (t + bt) / 2f;
                path.moveTo(l + c, t);
                path.lineTo(r - c, t);
                path.lineTo(r, mid);
                path.lineTo(r - c, bt);
                path.lineTo(l + c, bt);
                path.lineTo(l, mid);
            } else {               // alta: cantos chanfrados
                path.moveTo(l + c, t);
                path.lineTo(r - c, t);
                path.lineTo(r, t + c);
                path.lineTo(r, bt - c);
                path.lineTo(r - c, bt);
                path.lineTo(l + c, bt);
                path.lineTo(l, bt - c);
                path.lineTo(l, t + c);
            }
            path.close();
        }

        @Override public void draw(Canvas cv) {
            if (strokePx > 0f) cv.drawPath(path, glow);
            if (hasRim) cv.drawPath(path, rim);
            cv.drawPath(path, fill);
            if (strokePx > 0f) cv.drawPath(path, line);
        }

        @Override public void setAlpha(int a) { fill.setAlpha(a); line.setAlpha(a); glow.setAlpha(a / 3); rim.setAlpha(a); }
        @Override public void setColorFilter(ColorFilter f) { fill.setColorFilter(f); line.setColorFilter(f); rim.setColorFilter(f); }
        @Override public int getOpacity() { return PixelFormat.TRANSLUCENT; }
    }

    private static final int SILVER = 0xFFE3EAF0;

    /** Sprite do jogo (Store/menu/<name>.png) ajustado à altura da view, ou o desenho procedural. */
    static Drawable skinned(Context c, String name, Drawable fallback) {
        Drawable d = MenuSkin.bar(c, name);
        return d != null ? d : fallback;
    }

    /** Placa sem aro prateado (linhas de lista, chips). skewDp = tamanho das pontas. */
    static Drawable slant(Context c, int top, int bottom, int stroke, float strokeDp, float skewDp) {
        return new Slant(top, bottom, stroke, dp(c, strokeDp), dp(c, skewDp * 1.4f), 0);
    }

    /** Placa com aro prateado (botões e barras de título). */
    static Drawable plate(Context c, int top, int bottom, int stroke, float skewDp) {
        return new Slant(top, bottom, stroke, dp(c, 1.5f), dp(c, skewDp * 1.4f), SILVER);
    }

    static Drawable slantPressable(Context c, int topN, int botN, int topP, int botP,
                                   int stroke, float strokeDp, float skewDp) {
        StateListDrawable s = new StateListDrawable();
        s.addState(new int[]{android.R.attr.state_pressed},
                new Slant(topP, botP, stroke, dp(c, strokeDp), dp(c, skewDp * 1.4f), SILVER));
        s.addState(new int[]{},
                new Slant(topN, botN, stroke, dp(c, strokeDp), dp(c, skewDp * 1.4f), SILVER));
        return s;
    }

    static Drawable panelBackground(Context c) {
        Drawable d = MenuSkin.panel(c, "panel", dp(c, 1f) * 0.9f);
        return d != null ? d : new Slant(0xF0176B91, 0xF00A2C45, BLUE, dp(c, 2f), dp(c, 18f), SILVER);
    }

    /** Texto com contorno escuro (como os títulos dourados do jogo). */
    static final class OutlineText extends TextView {
        int outlineColor = 0xFF0A1A2A;
        float outlinePx;

        OutlineText(Context c) {
            super(c);
            outlinePx = dp(c, 3f);
        }

        @Override protected void onDraw(Canvas cv) {
            Layout l = getLayout();
            if (l == null || outlinePx <= 0f) {
                super.onDraw(cv);
                return;
            }
            float dy = 0f;
            if ((getGravity() & Gravity.VERTICAL_GRAVITY_MASK) == Gravity.CENTER_VERTICAL) {
                dy = Math.max(0f, (getHeight() - getCompoundPaddingTop() - getCompoundPaddingBottom() - l.getHeight()) / 2f);
            }
            TextPaint tp = l.getPaint();
            cv.save();
            cv.translate(getCompoundPaddingLeft(), getExtendedPaddingTop() + dy);
            tp.setShadowLayer(0, 0, 0, 0);
            tp.setStyle(Paint.Style.STROKE);
            tp.setStrokeJoin(Paint.Join.ROUND);
            tp.setStrokeWidth(outlinePx);
            tp.setColor(outlineColor);
            l.draw(cv);
            tp.setStyle(Paint.Style.FILL);
            tp.setColor(getCurrentTextColor());
            l.draw(cv);
            cv.restore();
        }
    }

    static TextView label(Context c, String text, float sp, int color, boolean bold) {
        TextView t;
        if (bold) {
            OutlineText o = new OutlineText(c);
            t = o;
            t.setTypeface(titleFont());
            t.setLetterSpacing(0.03f);
        } else {
            t = new TextView(c);
            t.setShadowLayer(dp(c, 3), 0, dp(c, 1), 0xFF000000);
        }
        t.setText(text);
        t.setTextSize(TypedValue.COMPLEX_UNIT_SP, sp);
        t.setTextColor(color);
        t.setFocusable(false);
        return t;
    }

    private static TextView button(Context c, String text, final Runnable onClick, String sprite,
                                   int topN, int botN, int topP, int botP, int stroke, int textColor) {
        TextView t = label(c, text.toUpperCase(), 15, textColor, true);
        t.setGravity(Gravity.CENTER);
        t.setMinHeight(dp(c, 48));
        t.setPadding(dp(c, 34), dp(c, 8), dp(c, 34), dp(c, 8));
        Drawable skin = MenuSkin.button(c, sprite);
        t.setBackground(skin != null ? skin : slantPressable(c, topN, botN, topP, botP, stroke, 1.5f, 14f));
        t.setClickable(true);
        t.setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) {
                pop(v);
                onClick.run();
            }
        });
        return t;
    }

    /** Botão azul (como "フォーメーション"). */
    static TextView pill(Context c, String text, final Runnable onClick) {
        return button(c, text, onClick, "bar_dark", 0xFF2D8FD0, 0xFF0B3A66, 0xFF55B6F0, 0xFF14548C, BLUE, GOLD);
    }

    /** Botão verde (como "オート最強"): a ação que confirma. */
    static TextView primary(Context c, String text, final Runnable onClick) {
        return button(c, text, onClick, "btn_green", 0xFF6BE03A, 0xFF16851A, 0xFF9CF26A, 0xFF22A52A, 0xFFB6FF8A, GOLD);
    }

    /** Duas setas « » verdes neon com brilho, sem fundo (como as do jogo). */
    static final class Chevron extends View {
        private final Paint glow = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint core = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final boolean right;

        Chevron(Context c, boolean right) {
            super(c);
            this.right = right;
            glow.setColor(0x6639FF14);
            glow.setStyle(Paint.Style.STROKE);
            glow.setStrokeJoin(Paint.Join.MITER);
            glow.setStrokeWidth(dp(c, 11f));
            core.setColor(GREEN);
            core.setStyle(Paint.Style.STROKE);
            core.setStrokeJoin(Paint.Join.MITER);
            core.setStrokeWidth(dp(c, 5f));
        }

        @Override protected void onDraw(Canvas cv) {
            float w = getWidth(), h = getHeight();
            Bitmap sprite = MenuSkin.bitmap(getContext(), "arrow_left");
            if (sprite != null) { // seta « do próprio jogo (espelhada para a direita)
                float sz = Math.min(w, h);
                float sc = sz / Math.max(sprite.getWidth(), sprite.getHeight());
                cv.save();
                cv.translate(w / 2f, h / 2f);
                cv.scale(right ? -sc : sc, sc);
                cv.drawBitmap(sprite, -sprite.getWidth() / 2f, -sprite.getHeight() / 2f, null);
                cv.restore();
                return;
            }
            float cx = w / 2f, cy = h / 2f, s = Math.min(w, h) * 0.26f;
            float dir = right ? 1f : -1f;
            for (int k = -1; k <= 1; k += 2) {
                float ox = cx + k * s * 0.55f;
                Path p = new Path();
                p.moveTo(ox - dir * s * 0.5f, cy - s * 1.2f);
                p.lineTo(ox + dir * s * 0.5f, cy);
                p.lineTo(ox - dir * s * 0.5f, cy + s * 1.2f);
                cv.drawPath(p, glow);
                cv.drawPath(p, core);
            }
        }
    }

    static View arrowButton(Context c, boolean right, final Runnable onClick) {
        FrameLayout f = new FrameLayout(c);
        f.setClickable(true);
        f.setFocusable(false);
        f.setContentDescription(right ? "next" : "previous");
        f.addView(new Chevron(c, right), new FrameLayout.LayoutParams(dp(c, 72), dp(c, 72)));
        f.setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) {
                pop(v);
                onClick.run();
            }
        });
        return f;
    }

    // ------------------------------------------------------------------ animações curtas

    static void pop(final View v) {
        v.animate().cancel();
        v.animate().scaleX(1.07f).scaleY(1.07f).setDuration(80).withEndAction(new Runnable() {
            @Override public void run() {
                v.animate().scaleX(1f).scaleY(1f).setDuration(120).start();
            }
        }).start();
    }

    static void slideIn(View v, int fromDp) {
        v.setTranslationX(-dp(v.getContext(), fromDp));
        v.setAlpha(0f);
        v.animate().translationX(0f).alpha(1f).setDuration(280)
                .setInterpolator(new DecelerateInterpolator()).start();
    }

    /** Sons de interface opcionais (menu_move.ogg / menu_ok.ogg / menu_back.ogg na pasta do jogo). */
    static void sfx(Context c, String name) {
        playSound(c, name);
    }

    // ------------------------------------------------------------------ peças de tela

    /** Chip prateado com seta ← (voltar), igual ao do canto superior esquerdo do jogo. */
    static View backChip(Context c, final Runnable onBack) {
        FrameLayout f = new FrameLayout(c);
        f.setBackground(plate(c, 0xFF59D0F2, 0xFF1A7FB0, BLUE, 12f));
        View arrow = new View(c) {
            private final Paint p = new Paint(Paint.ANTI_ALIAS_FLAG);
            @Override protected void onDraw(Canvas cv) {
                float w = getWidth(), h = getHeight(), cy = h / 2f;
                p.setStyle(Paint.Style.FILL);
                p.setColor(Color.WHITE);
                Path a = new Path();
                a.moveTo(w * 0.15f, cy);
                a.lineTo(w * 0.5f, cy - h * 0.38f);
                a.lineTo(w * 0.5f, cy - h * 0.16f);
                a.lineTo(w * 0.88f, cy - h * 0.16f);
                a.lineTo(w * 0.88f, cy + h * 0.16f);
                a.lineTo(w * 0.5f, cy + h * 0.16f);
                a.lineTo(w * 0.5f, cy + h * 0.38f);
                a.close();
                cv.drawPath(a, p);
            }
        };
        f.addView(arrow, new FrameLayout.LayoutParams(dp(c, 50), dp(c, 34), Gravity.CENTER));
        f.setClickable(onBack != null);
        if (onBack != null) {
            f.setOnClickListener(new View.OnClickListener() {
                @Override public void onClick(View v) {
                    pop(v);
                    onBack.run();
                }
            });
        }
        return f;
    }

    /**
     * Barra de título como a do jogo: título dourado à esquerda e contador/etapa à direita.
     * (Não há mais botão de voltar nos menus novos; o parâmetro onBack é ignorado.)
     */
    static View banner(Context c, String kicker, String title, Runnable onBack) {
        LinearLayout bar = new LinearLayout(c);
        bar.setOrientation(LinearLayout.HORIZONTAL);
        bar.setGravity(Gravity.CENTER_VERTICAL);
        bar.setBackground(skinned(c, "bar_blue", plate(c, 0xFF1D86B8, 0xFF0A3558, BLUE, 12f)));
        bar.setPadding(dp(c, 34), dp(c, 4), dp(c, 38), dp(c, 6));
        TextView t = label(c, title.toUpperCase(), 22, GOLD, true);
        bar.addView(t, new LinearLayout.LayoutParams(0, LinearLayout.LayoutParams.WRAP_CONTENT, 1f));
        TextView k = label(c, kicker.toUpperCase(), 18, Color.WHITE, true);
        bar.addView(k);
        bar.setMinimumHeight(dp(c, 46));
        slideIn(bar, 280);
        return bar;
    }

    static View banner(Context c, String kicker, String title) {
        return banner(c, kicker, title, null);
    }

    /** "1 CENÁRIO > 2 PALETA > 3 MÚSICA": etapa atual verde, concluídas azuis, futuras apagadas. */
    static View stepBar(Context c, String[] steps, int current) {
        if (steps == null || steps.length < 2) return null;
        LinearLayout row = new LinearLayout(c);
        row.setOrientation(LinearLayout.HORIZONTAL);
        for (int i = 0; i < steps.length; i++) {
            LinearLayout chip = new LinearLayout(c);
            chip.setOrientation(LinearLayout.HORIZONTAL);
            chip.setGravity(Gravity.CENTER_VERTICAL);
            Drawable bg;
            int textColor;
            if (i == current) {
                bg = skinned(c, "btn_green", plate(c, 0xFF6BE03A, 0xFF16851A, 0xFFB6FF8A, 8f));
                textColor = GOLD;
            } else if (i < current) {
                bg = skinned(c, "chip_blue", plate(c, 0xFF2D8FD0, 0xFF0B3A66, BLUE, 8f));
                textColor = Color.WHITE;
            } else {
                bg = skinned(c, "plate_grey", slant(c, 0xAA27506E, 0xAA0E2A40, 0x884FE3FF, 1f, 8f));
                textColor = 0x99FFFFFF;
            }
            chip.setBackground(bg);
            chip.setPadding(dp(c, 22), dp(c, 2), dp(c, 24), dp(c, 2));
            chip.setMinimumHeight(dp(c, 30));
            Bitmap digit = (i + 1) <= 9 ? MenuSkin.bitmap(c, "digit_" + (i + 1)) : null;
            if (digit != null) { // numeral dourado do próprio jogo
                android.widget.ImageView iv = new android.widget.ImageView(c);
                iv.setImageBitmap(digit);
                iv.setAlpha(i > current ? 0.55f : 1f);
                int hh = dp(c, 20);
                chip.addView(iv, new LinearLayout.LayoutParams(hh * digit.getWidth() / digit.getHeight(), hh));
            }
            TextView t = label(c, (digit != null ? " " : (i + 1) + "  ") + steps[i].toUpperCase(), 12, textColor, true);
            ((OutlineText) t).outlinePx = dp(c, 2.5f);
            chip.addView(t);
            LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.WRAP_CONTENT, LinearLayout.LayoutParams.WRAP_CONTENT);
            lp.rightMargin = dp(c, 2);
            row.addView(chip, lp);
        }
        return row;
    }

    /**
     * Fundo do jogo: grade verde em perspectiva (solid=true pinta o verde; false só sobrepõe linhas
     * por cima de uma imagem) + vinheta. Só anima enquanto está na tela e não consome toques.
     */
    static final class FxView extends View {
        private final boolean solid;
        private final Paint bg = new Paint();
        private final Paint line = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint vignette = new Paint();
        private final Paint gridPaint = new Paint(Paint.FILTER_BITMAP_FLAG);
        private final Rect dst = new Rect();
        private float t;
        private long last;
        private boolean running;
        private final Runnable step = new Runnable() {
            @Override public void run() {
                if (!running) return;
                long now = System.nanoTime();
                float dt = last == 0 ? 0.016f : Math.min(0.05f, (now - last) / 1e9f);
                last = now;
                t += dt;
                invalidate();
                postOnAnimation(this);
            }
        };

        FxView(Context c, boolean solid) {
            super(c);
            this.solid = solid;
            setWillNotDraw(false);
            line.setStyle(Paint.Style.STROKE);
            line.setStrokeWidth(dp(c, 1.6f));
        }

        @Override protected void onSizeChanged(int w, int h, int ow, int oh) {
            bg.setShader(new LinearGradient(0, 0, 0, h, 0xFF0C8F0C, 0xFF065206, Shader.TileMode.CLAMP));
            vignette.setShader(new RadialGradient(w / 2f, h / 2f, Math.max(w, h) * 0.7f,
                    new int[]{0x00000000, 0x00000000, 0xA0000000},
                    new float[]{0f, 0.6f, 1f}, Shader.TileMode.CLAMP));
        }

        @Override protected void onAttachedToWindow() {
            super.onAttachedToWindow();
            running = true;
            last = 0;
            postOnAnimation(step);
        }

        @Override protected void onDetachedFromWindow() {
            running = false;
            removeCallbacks(step);
            super.onDetachedFromWindow();
        }

        @Override protected void onDraw(Canvas cv) {
            int w = getWidth(), h = getHeight();
            if (w == 0) return;
            if (solid) {
                Bitmap grid = MenuSkin.bitmap(getContext(), "bg_grid");
                if (grid != null) { // fundo de grade do próprio jogo, preenchendo a tela (cover)
                    float sc = Math.max(w / (float) grid.getWidth(), h / (float) grid.getHeight());
                    float dw = grid.getWidth() * sc, dh = grid.getHeight() * sc;
                    dst.set((int) ((w - dw) / 2f), (int) ((h - dh) / 2f), (int) ((w + dw) / 2f), (int) ((h + dh) / 2f));
                    cv.drawBitmap(grid, null, dst, gridPaint);
                    cv.drawRect(0, 0, w, h, vignette);
                    return;
                }
                cv.drawRect(0, 0, w, h, bg);
            }
            int a = solid ? 0xB0 : 0x50;
            line.setColor((a << 24) | 0x0044FF22);
            // horizontais: espaçamento crescente de cima para baixo, deslizando devagar
            float drift = (t * 0.06f) % 1f;
            for (int i = 0; i < 9; i++) {
                float f = (i + drift) / 9f;
                float y = h * (f * f * 0.85f + 0.08f);
                cv.drawLine(0, y, w, y + h * 0.02f * (f - 0.5f), line);
            }
            // verticais em leque a partir de um ponto de fuga acima da tela
            float vx = w / 2f, vy = -h * 0.6f;
            for (int i = -8; i <= 8; i++) {
                float bx = w / 2f + i * w * 0.09f;
                cv.drawLine(vx + (bx - vx) * 0.25f, vy + (h - vy) * 0.25f, bx, h, line);
            }
            cv.drawRect(0, 0, w, h, vignette);
        }
    }

    static FxView addFx(Context c, FrameLayout root) {
        return addFx(c, root, false);
    }

    static FxView addFx(Context c, FrameLayout root, boolean solid) {
        FxView fx = new FxView(c, solid);
        root.addView(fx, new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.MATCH_PARENT));
        return fx;
    }

    /** Barrinhas de equalizador animadas: aparecem na faixa que está tocando a prévia. */
    static final class EqView extends View {
        private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final float[] phase = {0f, 1.3f, 2.1f, 0.7f, 1.8f};
        private final float[] rate = {7f, 9f, 6f, 8.5f, 7.5f};
        private float t;
        private boolean running;
        private final Runnable step = new Runnable() {
            @Override public void run() {
                if (!running) return;
                t += 0.016f;
                invalidate();
                postOnAnimation(this);
            }
        };

        EqView(Context c) {
            super(c);
            paint.setColor(GOLD);
        }

        @Override protected void onAttachedToWindow() {
            super.onAttachedToWindow();
            running = true;
            postOnAnimation(step);
        }

        @Override protected void onDetachedFromWindow() {
            running = false;
            removeCallbacks(step);
            super.onDetachedFromWindow();
        }

        @Override protected void onDraw(Canvas cv) {
            float w = getWidth(), h = getHeight();
            float bw = w / (phase.length * 2f - 1f);
            for (int i = 0; i < phase.length; i++) {
                float v = 0.3f + 0.7f * Math.abs((float) Math.sin(t * rate[i] + phase[i]));
                float left = i * bw * 2f;
                cv.drawRect(left, h * (1f - v), left + bw, h, paint);
            }
        }
    }
}
