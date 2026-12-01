//
// Decompiled by Jadx - 1407ms
//
package com.gdgohan.tapbattle.apk;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.RectF;
import android.opengl.GLES20;
import android.opengl.GLUtils;
import android.util.Log;
import javax.microedition.khronos.opengles.GL10;
import android.graphics.Typeface;
import android.graphics.BitmapFactory;
import android.content.res.AssetManager;
import java.io.InputStream;
import java.io.IOException;
import java.util.List;
import java.util.ArrayList;

public class StringTexture {
    private static final String TAG = "StringTexture";
    int[] tex;
    Bitmap _base = null;
    //Canvas canvas = null;
    //Paint paint = null;
    int ypos = 0;
    int drawCount = 0;
    boolean bFirstFlash = false;
    
    private static Typeface vf = Typeface.create(Typeface.MONOSPACE, 0);
    private static float[] era = new float[1024];
    Canvas canvas = new Canvas();
    Paint paint = new Paint(1);
    BitmapTextRenderer renderer = null;
    boolean newfont = false;

    // Fontes carregadas uma vez e reaproveitadas pelas instâncias (recarrega se o Config/Font.sav mudar).
    private static int cacheMode = -1;
    private static long cacheStamp = -1L;
    private static Typeface cacheFace = null;
    private static List<BitmapFont> cacheList = null;
    private Typeface face = null;   // fontes 1 (arquivo) e 3 (monospace); null = padrão do sistema

    public StringTexture() {
        this.tex = new int[1];
        this.tex[0] = 0;
        loadFont();
        CreateBitmap(512, 512);
    }

    /** Fontes bitmap (FILE:/W:/H:/C:/CHARACTERS: de Config/Font.sav). Arquivos ausentes/inválidos são ignorados. */
    private static List<BitmapFont> loadBitmapFonts(int count, boolean fromAssets) {
        List<BitmapFont> list = new ArrayList<>();
        for (int i = 0; i < count; i++) {
            String path = Utility.Font(i);
            if (path == null || path.length() == 0) continue;
            Bitmap bmp = null;
            try {
                if (fromAssets) {
                    InputStream is = Utility.activ.getAssets().open(path);
                    try {
                        bmp = BitmapFactory.decodeStream(is);
                    } finally {
                        try {
                            is.close();
                        } catch (IOException ignored) {
                        }
                    }
                } else {
                    bmp = BitmapFactory.decodeFile(AndroidData.getFile(Utility.activ, path).getAbsolutePath());
                }
            } catch (Exception e) {
                Log.e(TAG, "font " + path + ": " + e);
            }
            if (bmp == null) continue;
            // BUGFIX: o caminho era "FONT.sav" (raiz); o arquivo real é Config/Font.sav -> o mapa de caracteres vinha vazio
            String chars = Utility.getStringFromFile("Config/Font.sav", "CHARACTERS:", i);
            int w = Utility.FontValues(0, i), h = Utility.FontValues(1, i), c = Utility.FontValues(2, i);
            if (chars.length() == 0 || w <= 0 || h <= 0 || c <= 0) continue;
            list.add(new BitmapFont(bmp, chars, w, h, c));
        }
        return list;
    }

    /** FONT: 0=Padrão, 1=Fonte customizada (.ttf/.otf), 2=Fonte bitmap, 3=MONOSPACE, 4=Fonte original (assets). */
    private void loadFont() {
        List<BitmapFont> list = null;
        Typeface f = null;
        try {
            int count = Utility.getFonts();   // cria o Config/Font.sav padrão se não existir
            int mode = Utility.Font();
            long stamp = AndroidData.getFile(Utility.activ, "Config/Font.sav").lastModified();
            if (mode != cacheMode || stamp != cacheStamp) {
                Typeface nf = null;
                List<BitmapFont> nl = null;
                try {
                    switch (mode) {
                        case 1:
                            nf = Typeface.createFromFile(AndroidData.getFile(Utility.activ, Utility.Font(0)));
                            break;
                        case 2:
                            nl = loadBitmapFonts(count, false);
                            break;
                        case 3:
                            nf = Typeface.create(Typeface.MONOSPACE, 0);
                            break;
                        case 4:
                            nl = loadBitmapFonts(count, true);
                            break;
                        default:
                            break;
                    }
                } catch (Throwable t) {
                    Log.e(TAG, "font mode " + mode + ": " + t);   // arquivo ausente/inválido: cai na fonte padrão
                    nf = null;
                    nl = null;
                }
                if (nl != null && nl.isEmpty()) nl = null;
                cacheMode = mode;
                cacheStamp = stamp;
                cacheFace = nf;
                cacheList = nl;
            }
            f = cacheFace;
            list = cacheList;
        } catch (Throwable t) {
            Log.e(TAG, "loadFont: " + t);
        }
        this.face = f;
        if (list != null) {
            this.renderer = new BitmapTextRenderer(this.canvas, list);
            this.newfont = true;
        } else {
            this.renderer = null;
            this.newfont = false;
        }
    }

    public boolean CreateBitmap(int i, int i2) {
        try {
            if (this._base != null) {
                this._base.recycle();
            }
            this._base = Bitmap.createBitmap(i, i2, Bitmap.Config.ARGB_8888);
            if (this._base != null) {
                this.canvas = new Canvas(this._base);
                this.paint = new Paint();
                // BUGFIX: o novo Paint/Canvas perdia a fonte (modos 1/3) e o renderer bitmap ficava com o canvas antigo (modos 2/4)
                if (this.face != null) this.paint.setTypeface(this.face);
                if (this.renderer != null) this.renderer.setCanvas(this.canvas);
                return true;
            }
        } catch (Exception e) {
            Log.e(TAG, "63:" + e);
        }
        return false;
    }

    // GL10 mantido na assinatura - chamadores em TCBManajer nao precisam mudar.
    // Migracao ES 1.0 -> ES 2.0: internamente sempre usa GLES20 agora.
    public void Dispose(GL10 gl10) {
        try {
            if (this.tex[0] != 0) {
                GL10 g = AndroidGLTexture.glFor(gl10);
                if (g != null)
                g.glDeleteTextures(1, this.tex, 0);
            }
        } catch (Exception e) {
            Log.e(TAG, "96:" + e);
        }
        this.tex[0] = 0;
        if (this._base != null) {
            this._base.recycle();
            this._base = null;
        }
        // BUGFIX: sem resetar isto, um flash() apos novo CreateBitmap cairia
        // no caminho de "update" e chamaria texSubImage2D na textura 0.
        this.bFirstFlash = false;
    }

    // Chamado quando o contexto EGL foi destruido e recriado: o ID antigo e
    // invalido (NAO deve ser deletado - pertencia ao contexto morto) e a
    // textura precisa ser recriada do zero pelo caminho de primeira vez do
    // flash(). O Bitmap e mantido; o conteudo e redesenhado pelo jogo.
    public void invalidateGL() {
        this.tex[0] = 0;
        this.bFirstFlash = false;
    }

    public int GetHeight() {
        if (this._base != null) {
            return this._base.getHeight();
        }
        return 0;
    }

    public int GetImage() {
        return this.tex[0];
    }

    public int GetWidth() {
        if (this._base != null) {
            return this._base.getWidth();
        }
        return 0;
    }

    public void clear() {
        if (this._base != null) {
            this._base.eraseColor(0);
        }
        this.ypos = 0;
        this.drawCount = 0;
    }
    
    protected float textWidth(String str, int size) {
        try {
            if (this.ypos >= 512) {
                return 0.0f;
            }
            if (newfont && renderer.canRender(str)) {
                return renderer.textWidth(str, size);
            }
            this.paint.setTextSize(size);
            this.paint.getTextWidths(str, 0, str.length(), era);
            float f = 0.0f;
            for (int i = 0; i < str.length(); i++) {
                f += era[i];
            }
            return f;
        } catch (Exception e) {
            Log.e(TAG, "textWidth:" + e);
            return 0.0f;
        }
    }
    
    /*public RectF drawString(String str, int size, int r, int g, int b, int a) {
        float x = 0;
        float startX = 0;
        float maxX = 0;
        float startY = ypos;
    
        paint.setTextSize(size);
        paint.setAntiAlias(true);
        paint.setARGB(a, r, g, b);
        paint.setStyle(Paint.Style.FILL);
    
        Paint.FontMetrics fm = paint.getFontMetrics();
        int lineHeight = (int)(Math.abs(fm.top) + Math.abs(fm.bottom));
    
        int i = 0;
        while (i < str.length()) {
            char ch = str.charAt(i);
    
            // '_' = quebra de linha
            if (ch == '_') {
                maxX = Math.max(maxX, x);
                x = startX;
                ypos += lineHeight;
                i++;
                continue;
            }
    
            // '#' = comando
            if (ch == '#') {
                i++;
                if (i >= str.length()) break;
    
                char cmd = str.charAt(i);
    
                // '#c' = cor
                if (cmd == 'c') {
                    i++;
                    if (i < str.length()) {
                        int color = str.charAt(i) - '0';
                        // aplicar cor real aqui
                    }
                    i++;
                    continue;
                }
    
                // '#a' = atributo
                if (cmd == 'a') {
                    i++;
                    if (i < str.length()) {
                        int attr = str.charAt(i) - '0';
                        // substituir atributo aqui
                    }
                    i++;
                    continue;
                }
    
                continue;
            }
    
            // caractere normal
            canvas.drawText(
                String.valueOf(ch),
                x,
                ypos - fm.top,
                paint
            );
    
            float w = paint.measureText(String.valueOf(ch));
            x += w;
            maxX = Math.max(maxX, x);
            i++;
        }
    
        ypos += lineHeight;
        drawCount++;
    
        RectF rect = new RectF(
            0,
            startY,
            maxX,
            ypos
        );
        return rect;
    }*/

    public RectF drawString(String str, int size, int r, int g, int b, int a) {
        RectF rectF = new RectF();
        if (this.ypos >= 512) {
            return null;
        }
        // texto com caractere fora do mapa da fonte bitmap usa a fonte do sistema (ex.: japonês)
        if (newfont && renderer.canRender(str)) {
            renderer.setY(this.ypos);
            RectF bmpRect = renderer.drawString(str, size, r, g, b, a);
            float width = renderer.textWidth(str, size);
            float height = bmpRect.bottom - bmpRect.top;
            rectF.left = 0.0f;
            rectF.right = width;
            rectF.top = this.ypos;
            rectF.bottom = this.ypos + height;
            this.ypos += height;
            this.drawCount++;
            return rectF;
        }
        this.paint.setTextSize(size);
        this.paint.setAntiAlias(true);
        this.paint.setARGB(a, r, g, b);
        this.paint.setStyle(Paint.Style.FILL);
        Paint.FontMetrics fontMetrics = this.paint.getFontMetrics();
        int ceilTop = (int) Math.ceil(fontMetrics.top);
        int ceilBottom = (int) Math.ceil(fontMetrics.bottom);
        this.canvas.drawText(str, 0.0f, this.ypos - ceilTop, this.paint);
        float f = 0.0f;
        float[] widths = new float[str.length()];
        this.paint.getTextWidths(str, widths);
        for (float w : widths) {
            f += w;
        }
        rectF.left = 0.0f;
        rectF.right = f;
        rectF.top = this.ypos;
        rectF.bottom = this.ypos + Math.abs(ceilTop) + Math.abs(ceilBottom);
        this.ypos += Math.abs(ceilTop) + Math.abs(ceilBottom);
        this.drawCount++;
        return rectF;
    }

    // Migracao ES 1.0 -> ES 2.0: sempre usa GLES20 agora, sem pipeline fixo.
    public void flash(GL10 gl10) {
        if (this._base == null) {
            return;
        }
        GL10 g = AndroidGLTexture.glFor(gl10);
        if (g == null) return;
        if (this.bFirstFlash) {
            // -- Caminho de update: textura ja existe, so atualiza o conteudo --
            if (this.drawCount > 0) {
                // Em ES 2.0 Graphics2D.bindTexture() nao executa glBindTexture
                // imediatamente - o bind real fica para dentro de flash().
                // Drenamos o batch pendente primeiro para nao deixar draws usando
                // dados antigos da textura, depois fazemos bind explicito antes
                // de chamar texSubImage2D.
                Graphics2D.getInstance().flash(gl10);
                g.glActiveTexture(GL10.GL_TEXTURE0);
                g.glBindTexture(GL10.GL_TEXTURE_2D, this.tex[0]);
                GLUtils.texSubImage2D(GL10.GL_TEXTURE_2D, 0, 0, 0, this._base);
            }
            this.drawCount = 0;
            return;
        }
        // -- Primeira vez: cria e configura a textura -----------------------
        clear();
        g.glGenTextures(1, this.tex, 0);
        g.glBindTexture(GL10.GL_TEXTURE_2D, this.tex[0]);
        GLUtils.texImage2D(GL10.GL_TEXTURE_2D, 0, this._base, 0);
        g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_MIN_FILTER, GL10.GL_LINEAR);
        g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_MAG_FILTER, GL10.GL_LINEAR);
        // glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE) REMOVIDO.
        // Em ES 2.0 nao existe estado GL_TEXTURE_ENV; o comportamento de
        // multiplicacao corxtextura e implementado no fragment shader de Graphics2D.
        g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_WRAP_S, GL10.GL_CLAMP_TO_EDGE);
        g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_WRAP_T, GL10.GL_CLAMP_TO_EDGE);
        this.bFirstFlash = true;
    }
}
