package javax.microedition.lcdui;
public abstract class Displayable {
  CommandListener listener;
  public int getWidth() { return Emu.W; }
  public int getHeight() { return Emu.H; }
  public void addCommand(Command c) { }
  public void setCommandListener(CommandListener l) { listener = l; }
}
