package javax.microedition.m3g;
public class Texture2D {
  public static final int FILTER_BASE_LEVEL = 208, FILTER_LINEAR = 209, FILTER_NEAREST = 210, WRAP_CLAMP = 240, FUNC_MODULATE = 227;
  final Image2D i; boolean lin;
  public Texture2D(Image2D v) { i = v; }
  public void setFiltering(int a, int b) { lin = b == FILTER_LINEAR; } public void setWrapping(int a, int b) { } public void setBlending(int a) { }
}
