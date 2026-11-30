package com.gdgohan.tapbattle.apk;

import android.graphics.Canvas;
import android.graphics.LightingColorFilter;
import android.graphics.Rect;
import android.graphics.RectF;
import android.util.Log;
import java.util.List;
import android.graphics.Paint;
import android.widget.Toast;

public class BitmapTextRenderer {

    private static final String TAG = "BitmapTextRenderer";

    private Canvas canvas;
    private List<BitmapFont> fonts;

    private float ypos = 0;
    private int drawCount = 0;
    private final Paint paint = new Paint();
    private int lastRgb = -1;
    private LightingColorFilter tint = null;

    public BitmapTextRenderer(Canvas canvas, List<BitmapFont> fonts) {
        this.canvas = canvas;
        this.fonts = fonts;
    }

    public void setCanvas(Canvas c) {
        this.canvas = c;
    }

    /** true se todos os caracteres (exceto espaços/controle) existem na fonte bitmap (direto ou por acento composto). */
    public boolean canRender(String str) {
        for (int i = 0; i < str.length(); i++) {
            char c = str.charAt(i);
            if (Character.isWhitespace(c)) continue;
            if (findFont(c) != null) continue;
            AccentCombo combo = getAccentCombo(c);
            if (combo != null && findFont(combo.base) != null) continue;
            return false;
        }
        return true;
    }

    public void setY(float y) {
        this.ypos = y;
    }

    public float getY() {
        return ypos;
    }

    public int getDrawCount() {
        return drawCount;
    }

    // ================= BUSCA QUAL FONTE CONTÉM O CHAR =================

    private BitmapFont findFont(char c) {
        for (BitmapFont f : fonts) {
            if (f.getCharIndex(c) != -1) {
                return f;
            }
        }
        return null;
    }

    // ================= LARGURA DO TEXTO =================

    public float textWidth(String str, int size) {
        if (ypos >= 512) return 0;
    
        float total = 0;
    
        for (int i = 0; i < str.length(); i++) {
    
            char c = str.charAt(i);
    
            AccentCombo combo = getAccentCombo(c);
    
            if (combo != null) {
                BitmapFont font = findFont(combo.base);
                if (font != null) {
                    float scale = size / (float) font.charHeight;
                    total += font.charWidth * scale;
                } else {
                    total += size;
                }
                continue;
            }
    
            BitmapFont font = findFont(c);
    
            if (font == null) {
                total += size;
                continue;
            }
    
            float scale = size / (float) font.charHeight;
            total += font.charWidth * scale;
        }
    
        return total;
    }
    
    public boolean checkString(String str) {
        for (int i = 0; i < str.length(); i++) {
            char c = str.charAt(i);
            BitmapFont font = findFont(c);
            if (font == null) Toast.makeText(Utility.activ, "font is null", Toast.LENGTH_LONG).show();
            else if (getAccentCombo(c) == null) Toast.makeText(Utility.activ, "getAccentCombo(c) is null", Toast.LENGTH_LONG).show();
            if (!Character.isWhitespace(c) && font == null && getAccentCombo(c) == null) {
                return false;
            }
        }
        return true;
    }

    // ================= DESENHO =================

    public RectF drawString(String str, int size, int r, int g, int b, int a) {
    
        if (ypos >= 512) return null;
    
        float startX = 0;
        float drawX = startX;
        float drawY = ypos;
        float maxLineHeight = 0;
        float totalWidth = 0;
    
        for (int i = 0; i < str.length(); i++) {
    
            char c = str.charAt(i);
    
            // ===== TRATAMENTO DE CONTROLE =====
            if (c == '\n') {
                totalWidth = Math.max(totalWidth, drawX);
                drawX = startX;
                drawY += maxLineHeight;
                maxLineHeight = size;
                continue;
            }
    
            if (c == '\r') {
                continue;
            }
    
            if (c == '\t') {
                drawX += size * 3.5f;
                continue;
            }
    
            // ===== ACENTOS COMPOSTOS =====
            AccentCombo combo = null;
            
            // Só usa acento se o char não existir direto
            if (findFont(c) == null) {
                combo = getAccentCombo(c);
            }
    
            if (combo != null) {
    
                BitmapFont baseFont = findFont(combo.base);
                BitmapFont accentFont = findFont(combo.accent);
    
                if (baseFont != null) {
    
                    float scale = size / (float) baseFont.charHeight;
    
                    drawChar(baseFont, combo.base, drawX, drawY,
                            size, r, g, b, a);
    
                    if (accentFont != null) {
                        float accentY = drawY - (baseFont.charHeight * scale * combo.accentOffsetY);
                        drawChar(accentFont, combo.accent, drawX, accentY,
                                size, r, g, b, a);
                    }
    
                    drawX += baseFont.charWidth * scale;
                    maxLineHeight = Math.max(maxLineHeight, baseFont.charHeight * scale);
    
                } else {
                    drawX += size;
                    maxLineHeight = Math.max(maxLineHeight, size);
                }
                continue;
            }
    
            // ===== NORMAL =====
            BitmapFont font = findFont(c);
    
            if (font == null) {
                drawX += size;
                maxLineHeight = Math.max(maxLineHeight, size);
                continue;
            }
    
            float scale = size / (float) font.charHeight;
    
            drawChar(font, c, drawX, drawY,
                    size, r, g, b, a);
    
            drawX += font.charWidth * scale;
            maxLineHeight = Math.max(maxLineHeight, font.charHeight * scale);
        }
    
        totalWidth = Math.max(totalWidth, drawX);
    
        RectF rect = new RectF(
                0,
                ypos,
                totalWidth,
                drawY + maxLineHeight
        );
    
        ypos = drawY + maxLineHeight;
        drawCount++;
    
        return rect;
    }

    private void drawChar(BitmapFont font, char c, float x, float y, int size,
                      int r, int g, int b, int a) {
    
        float scale = size / (float) font.charHeight;
        int index = font.getCharIndex(c);
    
        if (index == -1) return;
    
        int srcX = (index % font.columns) * font.charWidth;
        int srcY = (index / font.columns) * font.charHeight;
    
        Rect src = new Rect(
            srcX,
            srcY,
            srcX + font.charWidth,
            srcY + font.charHeight
        );
    
        Rect dst = new Rect(
            (int) x,
            (int) y,
            (int) (x + font.charWidth * scale),
            (int) (y + font.charHeight * scale)
        );
    
        paint.setFilterBitmap(false);
        paint.setAntiAlias(false);
        // a cor do texto (r,g,b) multiplica o glifo (fonte branca -> cor do jogo; branco 255,255,255 = sem mudança)
        int rgb = ((r & 255) << 16) | ((g & 255) << 8) | (b & 255);
        if (rgb != lastRgb) {
            tint = rgb == 0xFFFFFF ? null : new LightingColorFilter(0xFF000000 | rgb, 0);
            lastRgb = rgb;
        }
        paint.setColorFilter(tint);
        paint.setAlpha(a);
    
        canvas.drawBitmap(font.bitmap, src, dst, paint);
    }
    
    private AccentCombo getAccentCombo(char c) {
    
        switch (c) {
    
            // ===== A =====
            case 'á': return new AccentCombo('a', '´', 0.30f);
            case 'Á': return new AccentCombo('A', '´', 0.30f);
            case 'à': return new AccentCombo('a', '`', 0.30f);
            case 'À': return new AccentCombo('A', '`', 0.30f);
            case 'â': return new AccentCombo('a', '^', 0.35f);
            case 'Â': return new AccentCombo('A', '^', 0.35f);
            case 'ã': return new AccentCombo('a', '~', 0.30f);
            case 'Ã': return new AccentCombo('A', '~', 0.30f);
            case 'ä': return new AccentCombo('a', '¨', 0.30f);
            case 'Ä': return new AccentCombo('A', '¨', 0.30f);
    
            // ===== E =====
            case 'é': return new AccentCombo('e', '´', 0.30f);
            case 'É': return new AccentCombo('E', '´', 0.30f);
            case 'è': return new AccentCombo('e', '`', 0.30f);
            case 'È': return new AccentCombo('E', '`', 0.30f);
            case 'ê': return new AccentCombo('e', '^', 0.35f);
            case 'Ê': return new AccentCombo('E', '^', 0.35f);
            case 'ë': return new AccentCombo('e', '¨', 0.30f);
            case 'Ë': return new AccentCombo('E', '¨', 0.30f);
    
            // ===== I =====
            case 'í': return new AccentCombo('i', '´', 0.20f);
            case 'Í': return new AccentCombo('I', '´', 0.20f);
            case 'ì': return new AccentCombo('i', '`', 0.20f);
            case 'Ì': return new AccentCombo('I', '`', 0.20f);
            case 'î': return new AccentCombo('i', '^', 0.25f);
            case 'Î': return new AccentCombo('I', '^', 0.25f);
            case 'ï': return new AccentCombo('i', '¨', 0.20f);
            case 'Ï': return new AccentCombo('I', '¨', 0.20f);
    
            // ===== O =====
            case 'ó': return new AccentCombo('o', '´', 0.30f);
            case 'Ó': return new AccentCombo('O', '´', 0.30f);
            case 'ò': return new AccentCombo('o', '`', 0.30f);
            case 'Ò': return new AccentCombo('O', '`', 0.30f);
            case 'ô': return new AccentCombo('o', '^', 0.35f);
            case 'Ô': return new AccentCombo('O', '^', 0.35f);
            case 'õ': return new AccentCombo('o', '~', 0.30f);
            case 'Õ': return new AccentCombo('O', '~', 0.30f);
            case 'ö': return new AccentCombo('o', '¨', 0.30f);
            case 'Ö': return new AccentCombo('O', '¨', 0.30f);
    
            // ===== U =====
            case 'ú': return new AccentCombo('u', '´', 0.30f);
            case 'Ú': return new AccentCombo('U', '´', 0.30f);
            case 'ù': return new AccentCombo('u', '`', 0.30f);
            case 'Ù': return new AccentCombo('U', '`', 0.30f);
            case 'û': return new AccentCombo('u', '^', 0.35f);
            case 'Û': return new AccentCombo('U', '^', 0.35f);
            case 'ü': return new AccentCombo('u', '¨', 0.30f);
            case 'Ü': return new AccentCombo('U', '¨', 0.30f);
    
            // ===== Y (caso raro, mas completo) =====
            case 'ý': return new AccentCombo('y', '´', 0.25f);
            case 'Ý': return new AccentCombo('Y', '´', 0.25f);
            case 'ÿ': return new AccentCombo('y', '¨', 0.25f);
            case 'Ÿ': return new AccentCombo('Y', '¨', 0.25f);
    
            // ===== C CEDILHA =====
            case 'Ç': return new AccentCombo('C', '¸', -0.20f);
            case 'ç': return new AccentCombo('c', '¸', -0.20f);
        }
    
        return null;
    }
    
    private static class AccentCombo {
        char base;
        char accent;
        float accentOffsetY;
    
        AccentCombo(char base, char accent, float offsetY) {
            this.base = base;
            this.accent = accent;
            this.accentOffsetY = offsetY;
        }
    }
}