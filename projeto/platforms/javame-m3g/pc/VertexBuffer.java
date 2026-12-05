package javax.microedition.m3g;
public class VertexBuffer {
  VertexArray p, t, c; float ps, ts;
  public void setPositions(VertexArray a, float s, float[] b) { p = a; ps = s; }
  public void setTexCoords(int i, VertexArray a, float s, float[] b) { t = a; ts = s; }
  public void setColors(VertexArray a) { c = a; }
}
