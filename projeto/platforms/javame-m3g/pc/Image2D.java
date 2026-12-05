package javax.microedition.m3g;
public class Image2D {
  public static final int ALPHA = 96, RGB = 99, RGBA = 100;
  final int w, h; final int[] px;
  private static void pot(int v) { if (Integer.bitCount(v) != 1) throw new IllegalArgumentException("lado " + v); }
  public Image2D(int f, int w, int h) { pot(w); pot(h); this.w = w; this.h = h; px = new int[w * h]; java.util.Arrays.fill(px, -1); }
  public Image2D(int f, int w, int h, byte[] i, byte[] p) {
    this(f, w, h);
    for (int k = 0; k < px.length; k++) { int q = (i[k] & 255) * 4; px[k] = (p[q + 3] & 255) << 24 | (p[q] & 255) << 16 | (p[q + 1] & 255) << 8 | p[q + 2] & 255; }
  }
  public void set(int x, int y, int ww, int hh, byte[] a) { for (int j = 0; j < hh; j++) for (int i = 0; i < ww; i++) px[(y + j) * w + x + i] = a[j * ww + i] << 24 | 0xffffff; }
}
