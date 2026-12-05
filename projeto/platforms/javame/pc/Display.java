package javax.microedition.lcdui;
public class Display {
  private static final Display D = new Display();
  public static Display getDisplay(javax.microedition.midlet.MIDlet m) { return D; }
  public void setCurrent(Displayable d) { Emu.canvas = (Canvas) d; }
}
