import javax.microedition.lcdui.Display;
import javax.microedition.midlet.MIDlet;

public final class Jogo extends MIDlet {
  private Screen s;
  public void startApp() { if (s == null) s = new Screen(this); Display.getDisplay(this).setCurrent(s); s.open(); }
  public void pauseApp() { if (s != null) s.close(); }
  public void destroyApp(boolean b) { if (s != null) s.close(); }
  void quit() { destroyApp(true); notifyDestroyed(); }
}
