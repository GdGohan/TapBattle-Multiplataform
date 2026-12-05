import javax.microedition.lcdui.*;
import javax.microedition.m3g.*;

/** Textos do jogo, escritos com a letra do celular. A textura guarda so a transparencia; a cor fica por linha. */
final class StringTexture {
  private static final int W = 512, H = 256;                       // a altura e contada como 512 pelo jogo
  private Image2D im;
  private int id, y, k = 1;
  private final int[] color = new int[H];

  int GetImage() { return id; }
  int GetWidth() { return W; }
  int GetHeight() { return H; }
  boolean CreateBitmap(int w, int h) { return true; }
  void Dispose(GL10 gl) { if (id != 0) AndroidGLTexture.free(id); id = 0; im = null; }
  void clear() { y = 0; }
  void flash(GL10 gl) { }
  int tint(float v, int c) { int k = (int) (v * H + 0.5f); return k < 0 || k >= H ? c : c & 0xff000000 | color[k] & 0xffffff; }

  RectF drawString(String s, int size, int r, int g, int b, int a) {
    Font f = Font.getFont(Font.FACE_SYSTEM, Font.STYLE_BOLD, size > 18 ? Font.SIZE_MEDIUM : Font.SIZE_SMALL);
    int w = Math.min(W, Math.max(1, f.stringWidth(s))), h = f.getHeight();
    if (y + h > H) y = 0;
    if (im == null) {
      try { if (((Integer) Graphics3D.getProperties().get("maxTextureDimension")).intValue() < W) k = 2; } catch (Exception e) { }
      im = new Image2D(Image2D.ALPHA, W / k, H / k); id = AndroidGLTexture.add(im, true, this);
    }
    h = h + 1 & ~1;
    Image t = Image.createImage(w, h);                             // fundo branco, letra preta
    Graphics q = t.getGraphics();
    q.setColor(0); q.setFont(f); q.drawString(s, 0, 0, Graphics.TOP | Graphics.LEFT);
    int p = W / k; int[] row = new int[w], sum = new int[p + 1]; byte[] out = new byte[p * (h / k)];
    for (int j = 0; j < h; j++) {                                  // celular com textura de ate 256: a media de 2x2 pontos
      t.getRGB(row, 0, w, 0, j, w, 1);
      for (int i = 0; i < w; i++) sum[i / k] += 255 - (row[i] >> 8 & 255);
      color[y + j] = r << 16 | g << 8 | b;
      if ((j + 1) % k == 0) for (int i = 0; i < p; i++) { out[j / k * p + i] = (byte) (sum[i] / (k * k)); sum[i] = 0; }
    }
    im.set(0, y / k, p, h / k, out);
    RectF o = new RectF();
    o.right = w; o.top = y; o.bottom = y + h; y += h;
    return o;
  }
}
