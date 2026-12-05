package javax.microedition.lcdui;
public class Font {
  public static final int FACE_SYSTEM = 0, STYLE_BOLD = 1, SIZE_MEDIUM = 0, SIZE_SMALL = 8;
  final java.awt.Font f = new java.awt.Font("SansSerif", java.awt.Font.BOLD, Emu.W >= 240 ? 13 : 10);
  final java.awt.FontMetrics m = new java.awt.image.BufferedImage(1, 1, 1).getGraphics().getFontMetrics(f);
  public static Font getFont(int a, int b, int c) { return new Font(); }
  public int getHeight() { return m.getHeight(); }
  public int stringWidth(String s) { return m.stringWidth(s); }
}
