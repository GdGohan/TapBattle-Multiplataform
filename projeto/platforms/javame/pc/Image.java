package javax.microedition.lcdui;
public class Image {
  final java.awt.image.BufferedImage im;
  Image(java.awt.image.BufferedImage i) { im = i; }
  public static Image createImage(String n) throws java.io.IOException {
    java.io.InputStream s = Image.class.getResourceAsStream(n); if (s == null) throw new java.io.IOException(n);
    return new Image(javax.imageio.ImageIO.read(s));
  }
  public static Image createImage(int w, int h) {
    java.awt.image.BufferedImage b = new java.awt.image.BufferedImage(w, h, 1); java.awt.Graphics g = b.getGraphics();
    g.setColor(java.awt.Color.WHITE); g.fillRect(0, 0, w, h); return new Image(b);
  }
  public void getRGB(int[] d, int o, int s, int x, int y, int w, int h) { im.getRGB(x, y, w, h, d, o, s); }
  public Graphics getGraphics() { return new Graphics(im.createGraphics()); }
  public int getWidth() { return im.getWidth(); }
  public int getHeight() { return im.getHeight(); }
}
