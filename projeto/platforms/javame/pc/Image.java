package javax.microedition.lcdui;
public class Image {
  final java.awt.image.BufferedImage im;
  Image(java.awt.image.BufferedImage i) { im = i; }
  public static Image createImage(String n) throws java.io.IOException {
    java.io.InputStream s = Image.class.getResourceAsStream(n); if (s == null) throw new java.io.IOException(n);
    return new Image(javax.imageio.ImageIO.read(s));
  }
  public static Image createImage(int w, int h) { return new Image(new java.awt.image.BufferedImage(w, h, 1)); }
  public Graphics getGraphics() { return new Graphics(im.createGraphics()); }
  public int getWidth() { return im.getWidth(); }
  public int getHeight() { return im.getHeight(); }
}
