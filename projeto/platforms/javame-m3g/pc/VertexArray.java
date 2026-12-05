package javax.microedition.m3g;
public class VertexArray {
  final int nc, size; final int[] d;
  public VertexArray(int n, int c, int s) { if (c < 2 || c > 4 || s < 1 || s > 2) throw new IllegalArgumentException(); nc = c; size = s; d = new int[n * c]; }
  public void set(int f, int n, short[] v) { if (size != 2 || v.length < n * nc) throw new IllegalArgumentException(); for (int i = 0; i < n * nc; i++) d[f * nc + i] = v[i]; }
  public void set(int f, int n, byte[] v) { if (size != 1 || v.length < n * nc) throw new IllegalArgumentException(); for (int i = 0; i < n * nc; i++) d[f * nc + i] = v[i]; }
}
