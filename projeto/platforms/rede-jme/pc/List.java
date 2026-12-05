package javax.microedition.lcdui;
public class List extends Displayable {
  public List(String title, int type) { }
  public int append(String s, Image i) { return 0; }
  public int getSelectedIndex() { return Integer.getInteger("tcb.lista", 0); }
}
