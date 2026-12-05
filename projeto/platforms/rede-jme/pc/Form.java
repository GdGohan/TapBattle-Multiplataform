package javax.microedition.lcdui;
public class Form extends Displayable {
  public Form(String title) { }
  public int append(String s) { System.out.println("aviso: " + s); return 0; }
}
