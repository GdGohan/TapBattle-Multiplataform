package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.RectF;
import android.view.View;

import java.io.File;
import java.io.InputStream;
import java.util.HashMap;

/**
 * Chave de torneio em pirâmide (duas metades convergindo para a final no centro).
 * Nível 0 = lutadores iniciais; nível R = campeão.
 * Caminho do jogador em dourado; luta atual com borda vermelha; adversários já vencidos esmaecidos.
 */
public class TournamentBracketView extends View {

    private final int rounds, size, playerSlot, stage;
    private final int[] slots;
    private final int[][] aiWin;
    private final Paint line = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint fill = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint text = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final HashMap<Integer, Bitmap> icons = new HashMap<Integer, Bitmap>();
    private int iconPx = 0;
    // imagens opcionais (fallback = desenho padrão): Config/Tournament/slot.png, slot_player.png, slot_current.png
    private final Bitmap slotNormal, slotPlayer, slotCurrent;

    public TournamentBracketView(Context c, int rounds, int[] slots, int[][] aiWin, int playerSlot, int stage) {
        super(c);
        this.rounds = rounds;
        this.size = 1 << rounds;
        this.slots = slots;
        this.aiWin = aiWin;
        this.playerSlot = playerSlot;
        this.stage = stage;
        slotNormal = ExtraModes.loadBitmap("Config/Tournament/slot.png");
        slotPlayer = ExtraModes.loadBitmap("Config/Tournament/slot_player.png");
        slotCurrent = ExtraModes.loadBitmap("Config/Tournament/slot_current.png");
        line.setStyle(Paint.Style.STROKE);
        text.setTextAlign(Paint.Align.CENTER);
        text.setColor(Color.WHITE);
        text.setFakeBoldText(true);
    }

    private Bitmap icon(int id) {
        Bitmap b = icons.get(id);
        if (b != null || icons.containsKey(id)) return b;
        String name = "Store/char" + (id < 10 ? "0" : "") + id + ".png";
        try {
            Bitmap raw = null;
            File f = Utility.getFile(name);
            if (f.exists()) {
                raw = BitmapFactory.decodeFile(f.getAbsolutePath());
            } else {
                InputStream in = getContext().getAssets().open(name);
                try {
                    raw = BitmapFactory.decodeStream(in);
                } finally {
                    in.close();
                }
            }
            if (raw != null && iconPx > 0) b = Bitmap.createScaledBitmap(raw, iconPx, iconPx, true);
        } catch (Exception ignored) {
            b = null;
        }
        icons.put(id, b);
        return b;
    }

    private float nodeX(int level, int b, float w, float colW) {
        if (level == rounds) return w / 2f;
        int perLevel = size >> level;
        boolean left = b < perLevel / 2;
        return left ? (level + 0.5f) * colW : w - (level + 0.5f) * colW;
    }

    private float nodeY(int level, int b, float h) {
        if (level == rounds) return h / 2f;
        int perLevel = size >> level;
        int perSide = perLevel / 2;
        int bi = b % perSide;
        return (bi + 0.5f) * (h / perSide);
    }

    @Override
    protected void onDraw(Canvas cv) {
        super.onDraw(cv);
        float w = getWidth(), h = getHeight();
        if (w <= 0 || h <= 0) return;
        float colW = w / (2 * rounds + 1);
        float rowH = h / (size / 2f);
        float box = Math.min(colW * 0.78f, rowH * 0.88f);
        int newPx = Math.max(8, (int) box - 4);
        if (newPx != iconPx) {
            iconPx = newPx;
            icons.clear();
        }
        text.setTextSize(Math.max(9f, box * 0.34f));
        float stroke = Math.max(2f, box * 0.07f);

        // 1) linhas
        for (int L = 0; L < rounds; L++) {
            int n = size >> L;
            for (int b = 0; b < n; b++) {
                float x = nodeX(L, b, w, colW), y = nodeY(L, b, h);
                int pb = b / 2;
                float px = nodeX(L + 1, pb, w, colW), py = nodeY(L + 1, pb, h);
                float xm = (x + px) / 2f;
                boolean onPath = (playerSlot >> L) == b && L < stage + 1;
                boolean dim = L < stage && (playerSlot >> L) != b;
                line.setStrokeWidth(onPath ? stroke * 1.6f : stroke);
                line.setColor(onPath ? 0xFFFFD34D : (dim ? 0x4439C6FF : 0xAA39C6FF));
                cv.drawLine(x, y, xm, y, line);
                cv.drawLine(xm, y, xm, py, line);
                cv.drawLine(xm, py, px, py, line);
            }
        }

        // 2) nós
        for (int L = 0; L <= rounds; L++) {
            int n = size >> L;
            for (int b = 0; b < n; b++) {
                float x = nodeX(L, b, w, colW), y = nodeY(L, b, h);
                boolean mine = (playerSlot >> L) == b;
                boolean current = L == stage && (mine || (playerSlot >> L) == (b ^ 1));
                boolean beaten = L < stage && !mine && (playerSlot >> L) == (b ^ 1);
                boolean known = L <= stage || L == 0;
                float half = box / 2f;
                if (L == rounds) half *= 1.15f;
                RectF r = new RectF(x - half, y - half, x + half, y + half);

                Bitmap frame = (mine && slotPlayer != null) ? slotPlayer : slotNormal;
                fill.setStyle(Paint.Style.FILL);
                fill.setColor(0xFF0B2A4A);
                fill.setAlpha(beaten ? 110 : 255);
                if (frame != null) cv.drawBitmap(frame, null, r, fill);
                else cv.drawRoundRect(r, 6, 6, fill);

                int id = L == 0 ? slots[b] : aiWin[L][b];
                if (known) {
                    Bitmap ic = icon(id);
                    if (ic != null) {
                        fill.setAlpha(beaten ? 110 : 255);
                        cv.drawBitmap(ic, x - ic.getWidth() / 2f, y - ic.getHeight() / 2f, fill);
                    } else {
                        text.setAlpha(beaten ? 110 : 255);
                        cv.drawText(String.valueOf(id), x, y + text.getTextSize() / 3f, text);
                    }
                } else {
                    text.setAlpha(160);
                    cv.drawText("?", x, y + text.getTextSize() / 3f, text);
                }
                text.setAlpha(255);

                if (current && slotCurrent != null) {
                    float g = box * 0.08f;
                    cv.drawBitmap(slotCurrent, null, new RectF(r.left - g, r.top - g, r.right + g, r.bottom + g), null);
                } else if (frame == null || current) {
                    line.setStrokeWidth(current ? stroke * 1.8f : stroke);
                    line.setColor(current ? 0xFFFF4040 : (mine ? 0xFFFFD34D : 0x8839C6FF));
                    cv.drawRoundRect(r, 6, 6, line);
                }
            }
        }
    }
}
