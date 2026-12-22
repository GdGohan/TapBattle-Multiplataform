package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.graphics.Color;
import android.graphics.drawable.GradientDrawable;
import android.view.Gravity;
import android.view.View;
import android.view.ViewGroup;
import android.widget.LinearLayout;
import android.widget.TextView;

/**
 * Teclado proprio na tela, para campos de texto curtos (IP e porta do multiplayer). Independe do teclado do sistema:
 * no Android o teclado do sistema some ao fechar e nao ha como chama-lo de novo, e no PSP o OSK nem sempre abre.
 * Sao Views comuns (LinearLayout + TextView com clique), entao funciona igual no APK e nos ports em C (toque, mouse, direcional + confirmar).
 *
 * Uso: {@code OnScreenKeyboard kb = new OnScreenKeyboard(ctx, dicas, valores, soNumero); builder.setView(kb.view());}
 * e, no OK, {@code kb.getText(i)}. Cada campo e um painel clicavel (o ativo fica destacado); as teclas editam o campo ativo.
 */
public final class OnScreenKeyboard {
    static final String ROW1 = "1234567890";
    static final String ROW2 = "qwertyuiop";
    static final String ROW3 = "asdfghjkl";
    static final String ROW4 = "zxcvbnm";

    final Context ctx;
    final String[] hints;
    final String[] values;
    final boolean[] numeric;
    final TextView[] shown;
    final LinearLayout letters;
    int active;
    boolean upper;

    public OnScreenKeyboard(Context ctx, String[] hints, String[] initial, boolean[] numericOnly) {
        this.ctx = ctx;
        this.hints = hints;
        this.values = new String[hints.length];
        for (int i = 0; i < hints.length; i++) this.values[i] = initial != null && initial[i] != null ? initial[i] : "";
        this.numeric = numericOnly;
        this.shown = new TextView[hints.length];
        this.letters = new LinearLayout(ctx);
        this.active = 0;
    }

    public String getText(int i) {
        return values[i];
    }

    // ------------------------------------------------------------------ montagem

    static int dp(Context c, float v) {
        return (int) (v * c.getResources().getDisplayMetrics().density + 0.5f);
    }

    static GradientDrawable box(int fill, int stroke, int radiusDp, Context c) {
        GradientDrawable g = new GradientDrawable();
        g.setColor(fill);
        g.setStroke(dp(c, 2), stroke);
        g.setCornerRadius(dp(c, radiusDp));
        return g;
    }

    public View view() {
        android.util.DisplayMetrics dm = ctx.getResources().getDisplayMetrics();
        int total = dm.widthPixels - dp(ctx, 56);
        if (total > dp(ctx, 520)) total = dp(ctx, 520);
        int keyW = total / 10;
        int keyH = Math.min(dp(ctx, 40), dm.heightPixels / 12);
        LinearLayout col = new LinearLayout(ctx);
        col.setOrientation(LinearLayout.VERTICAL);
        col.setGravity(Gravity.CENTER_HORIZONTAL);
        for (int i = 0; i < hints.length; i++) {
            TextView t = new TextView(ctx);
            t.setTextSize(16);
            t.setTextColor(Color.WHITE);
            t.setGravity(Gravity.LEFT | Gravity.CENTER_VERTICAL);
            t.setPadding(dp(ctx, 8), 0, dp(ctx, 8), 0);
            shown[i] = t;
            final int idx = i;
            t.setOnClickListener(new View.OnClickListener() {
                public void onClick(View v) {
                    select(idx);
                }
            });
            col.addView(t, new LinearLayout.LayoutParams(keyW * 10, keyH));
        }
        col.addView(row(ROW1, keyW, keyH));
        letters.setOrientation(LinearLayout.VERTICAL);
        letters.addView(row(ROW2, keyW, keyH));
        letters.addView(row(ROW3, keyW, keyH));
        letters.addView(lastLetters(keyW, keyH));
        col.addView(letters);
        col.addView(symbols(keyW, keyH));
        refresh();
        return col;
    }

    View row(String chars, int keyW, int keyH) {
        LinearLayout r = new LinearLayout(ctx);
        r.setOrientation(LinearLayout.HORIZONTAL);
        r.setGravity(Gravity.CENTER_HORIZONTAL);
        for (int i = 0; i < chars.length(); i++) {
            r.addView(key(chars.substring(i, i + 1), 0), new LinearLayout.LayoutParams(keyW, keyH));
        }
        return r;
    }

    View lastLetters(int keyW, int keyH) {
        LinearLayout r = new LinearLayout(ctx);
        r.setOrientation(LinearLayout.HORIZONTAL);
        r.setGravity(Gravity.CENTER_HORIZONTAL);
        r.addView(key("Aa", 3), new LinearLayout.LayoutParams(keyW + keyW / 2, keyH));
        for (int i = 0; i < ROW4.length(); i++) {
            r.addView(key(ROW4.substring(i, i + 1), 0), new LinearLayout.LayoutParams(keyW, keyH));
        }
        r.addView(key("<", 1), new LinearLayout.LayoutParams(keyW + keyW / 2, keyH));
        return r;
    }

    View symbols(int keyW, int keyH) {
        LinearLayout r = new LinearLayout(ctx);
        r.setOrientation(LinearLayout.HORIZONTAL);
        r.setGravity(Gravity.CENTER_HORIZONTAL);
        r.addView(key(".", 0), new LinearLayout.LayoutParams(keyW, keyH));
        r.addView(key(":", 0), new LinearLayout.LayoutParams(keyW, keyH));
        r.addView(key("-", 0), new LinearLayout.LayoutParams(keyW, keyH));
        r.addView(key("/", 0), new LinearLayout.LayoutParams(keyW, keyH));
        r.addView(key("<", 1), new LinearLayout.LayoutParams(keyW * 2, keyH));
        r.addView(key("Clear", 2), new LinearLayout.LayoutParams(keyW * 2, keyH));
        r.addView(key("Next", 4), new LinearLayout.LayoutParams(keyW * 2, keyH));
        return r;
    }

    /** kind: 0 = caractere, 1 = apagar, 2 = limpar, 3 = maiusculas, 4 = proximo campo. */
    View key(final String label, final int kind) {
        LinearLayout k = new LinearLayout(ctx);
        k.setGravity(Gravity.CENTER);
        k.setBackground(box(0xFF0B2A4A, 0xFF39C6FF, 6, ctx));
        TextView t = new TextView(ctx);
        t.setText(label);
        t.setTextSize(15);
        t.setTextColor(Color.WHITE);
        t.setGravity(Gravity.CENTER);
        k.addView(t, new LinearLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT));
        k.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                press(label, kind);
            }
        });
        return k;
    }

    // ------------------------------------------------------------------ comportamento

    void select(int i) {
        active = i;
        refresh();
    }

    void press(String label, int kind) {
        String cur = values[active];
        if (kind == 1) {
            if (cur.length() > 0) values[active] = cur.substring(0, cur.length() - 1);
        } else if (kind == 2) {
            values[active] = "";
        } else if (kind == 3) {
            upper = !upper;
        } else if (kind == 4) {
            active = (active + 1) % values.length;
        } else {
            String c = label;
            if (upper) c = c.toUpperCase();
            if (cur.length() < 64) values[active] = cur + c;
        }
        refresh();
    }

    void refresh() {
        for (int i = 0; i < shown.length; i++) {
            String v = values[i];
            boolean empty = v.length() == 0;
            shown[i].setText(empty ? hints[i] : v + (i == active ? "_" : ""));
            shown[i].setTextColor(empty ? 0xFF9FB6C9 : Color.WHITE);
            shown[i].setBackground(box(0xFF102F52, i == active ? 0xFFFFD34D : 0xFF39C6FF, 4, ctx));
        }
        // campo so numerico: esconde as letras (o IP tambem usa so digitos, '.' e ':')
        boolean onlyNum = numeric != null && numeric[active];
        letters.setVisibility(onlyNum ? View.GONE : View.VISIBLE);
    }
}
