package javax.microedition.lcdui;
public class Display {
  private static final Display D = new Display();
  public static Display getDisplay(javax.microedition.midlet.MIDlet m) { return D; }
  /** No PC, a lista e a caixa de texto respondem sozinhas (-Dtcb.lista=N escolhe a linha), para os testes de rede. */
  public void setCurrent(final Displayable d) {
    if (d instanceof Canvas) { Emu.canvas = (Canvas) d; return; }
    if (d instanceof List || d instanceof TextBox) {
      final Command ok = new Command("OK", Command.OK, 1);
      new Thread() { public void run() { try { Thread.sleep(50); } catch (InterruptedException e) { } if (d.listener != null) d.listener.commandAction(ok, d); } }.start();
    }
  }
}
