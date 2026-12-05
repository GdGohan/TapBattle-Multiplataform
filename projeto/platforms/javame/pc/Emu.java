package javax.microedition.lcdui;
import java.awt.event.*;
import java.awt.image.BufferedImage;
import javax.swing.*;

/** Abre o jogo no PC: java -cp pc;app;res240 javax.microedition.lcdui.Emu [240x320] [toque]
 *  Teste automatico: mais "quadro:tecla;quadro:tecla" (tecla negativa no quadro = soltar), pasta das imagens e de quantos em quantos quadros salvar; para no quadro do 4o argumento. */
public class Emu {
  static int W = 240, H = 320, n;
  static boolean touch;
  static Canvas canvas;
  private static BufferedImage im;
  private static JComponent view;
  private static String[] script;
  private static String dir;
  private static int every, last;

  static void frame(Canvas c) {
    BufferedImage b = new BufferedImage(W, H, 1);
    Graphics g = new Graphics(b.createGraphics()); g.target = b; c.paint(g);
    im = b; n++;
    if (view != null) { view.repaint(); return; }
    try {
      for (String s : script) if (s.length() > 0) {
        String[] p = s.split(":"); int f = Integer.parseInt(p[0]);
        if (p[1].indexOf(',') > 0) {                                  // quadro:x,y = toque na tela
          int x = Integer.parseInt(p[1].split(",")[0]), y = Integer.parseInt(p[1].split(",")[1]);
          if (f == n) c.pointerPressed(x, y);
          if (f + 5 == n) c.pointerReleased(x, y);
          continue;
        }
        int k = Integer.parseInt(p[1]), len = p.length > 2 ? Integer.parseInt(p[2]) : 1;
        if (f == n) c.keyPressed(k);
        if (f + len == n) c.keyReleased(k);
      }
      if (n % every == 0) javax.imageio.ImageIO.write(b, "png", new java.io.File(dir, "f" + (10000 + n) + ".png"));
    } catch (Exception e) { e.printStackTrace(); }
    if (n >= last) System.exit(0);
  }

  public static void main(String[] a) throws Exception {
    if (a.length > 0) { W = Integer.parseInt(a[0].split("x")[0]); H = Integer.parseInt(a[0].split("x")[1]); }
    touch = a.length > 1 && a[1].equals("toque");
    if (a.length > 5) { script = a[2].split(";"); dir = a[3]; every = Integer.parseInt(a[4]); last = Integer.parseInt(a[5]); } else window();
    ((javax.microedition.midlet.MIDlet) Class.forName(System.getProperty("midlet", "Tcb")).newInstance()).startApp();
  }

  private static int key(KeyEvent e) {
    switch (e.getKeyCode()) { case KeyEvent.VK_UP: return -1; case KeyEvent.VK_DOWN: return -2; case KeyEvent.VK_LEFT: return -3; case KeyEvent.VK_RIGHT: return -4; case KeyEvent.VK_ENTER: return -5; case KeyEvent.VK_ESCAPE: return -7; }
    int c = e.getKeyCode(); return c >= KeyEvent.VK_NUMPAD0 && c <= KeyEvent.VK_NUMPAD9 ? c - KeyEvent.VK_NUMPAD0 + 48 : e.getKeyChar();
  }

  private static void window() {
    final java.util.Set<Integer> down = new java.util.HashSet<Integer>();
    view = new JComponent() { protected void paintComponent(java.awt.Graphics g) { if (im != null) g.drawImage(im, 0, 0, W * 2, H * 2, null); } };
    view.setPreferredSize(new java.awt.Dimension(W * 2, H * 2));
    view.addMouseListener(new MouseAdapter() {
      public void mousePressed(MouseEvent e) { if (touch) canvas.pointerPressed(e.getX() / 2, e.getY() / 2); }
      public void mouseReleased(MouseEvent e) { if (touch) canvas.pointerReleased(e.getX() / 2, e.getY() / 2); }
    });
    JFrame f = new JFrame("Tap Battle - JavaME");
    f.addKeyListener(new KeyAdapter() {
      public void keyPressed(KeyEvent e) { if (down.add(key(e))) canvas.keyPressed(key(e)); }
      public void keyReleased(KeyEvent e) { down.remove(key(e)); canvas.keyReleased(key(e)); }
    });
    f.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE); f.add(view); f.pack(); f.setLocationRelativeTo(null); f.setVisible(true);
  }
}
