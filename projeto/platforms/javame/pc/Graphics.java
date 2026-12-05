package javax.microedition.lcdui;
public class Graphics {
  public static final int HCENTER = 1, VCENTER = 2, LEFT = 4, RIGHT = 8, TOP = 16, BOTTOM = 32;
  private final java.awt.Graphics2D g;
  private Font f = new Font();
  public java.awt.image.BufferedImage target;
  Graphics(java.awt.Graphics2D g) { this.g = g; g.setFont(f.f); }
  public void setColor(int c) { g.setColor(new java.awt.Color(c)); }
  public void setFont(Font n) { f = n; g.setFont(n.f); }
  public void setClip(int x, int y, int w, int h) { g.setClip(x, y, w, h); }
  public void fillRect(int x, int y, int w, int h) { if (w > 0 && h > 0) g.fillRect(x, y, w, h); }
  public void drawRect(int x, int y, int w, int h) { g.drawRect(x, y, w, h); }
  public void drawLine(int a, int b, int c, int d) { g.drawLine(a, b, c, d); }
  public void fillArc(int x, int y, int w, int h, int a, int b) { g.fillArc(x, y, w, h, a, b); }
  public void drawString(String s, int x, int y, int a) { int w = f.stringWidth(s); g.drawString(s, (a & HCENTER) != 0 ? x - w / 2 : (a & RIGHT) != 0 ? x - w : x, y + f.m.getAscent()); }
  public void drawImage(Image i, int x, int y, int a) { g.drawImage(i.im, (a & HCENTER) != 0 ? x - i.getWidth() / 2 : x, y, null); }
  /** Tao rigoroso quanto o celular: regiao fora da imagem e erro. */
  public void drawRegion(Image i, int sx, int sy, int w, int h, int t, int x, int y, int a) {
    if (sx < 0 || sy < 0 || w < 0 || h < 0 || sx + w > i.getWidth() || sy + h > i.getHeight()) throw new IllegalArgumentException("drawRegion");
    if (t == 2) g.drawImage(i.im, x + w, y, x, y + h, sx, sy, sx + w, sy + h, null); else g.drawImage(i.im, x, y, x + w, y + h, sx, sy, sx + w, sy + h, null);
  }
}
