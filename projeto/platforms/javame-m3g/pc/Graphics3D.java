package javax.microedition.m3g;
/** Desenha por software so o que o jogo usa: retangulos em tiras de 4 pontos. */
public class Graphics3D {
  private static final Graphics3D I = new Graphics3D();
  private java.awt.image.BufferedImage b; private int vx, vy, vw, vh; private float[] m;
  public static Graphics3D getInstance() { return I; }
  public static java.util.Hashtable getProperties() { java.util.Hashtable h = new java.util.Hashtable(); h.put("maxTextureDimension", Integer.getInteger("textura", 1024)); return h; }
  public void bindTarget(Object o) { if (b != null) throw new IllegalStateException(); b = ((javax.microedition.lcdui.Graphics) o).target; }
  public void releaseTarget() { b = null; }
  public void setViewport(int x, int y, int w, int h) { vx = x; vy = y; vw = w; vh = h; }
  public void setCamera(Camera c, Transform t) { m = c.t.m; }
  public void resetLights() { }
  public void clear(Background g) { java.awt.Graphics q = b.getGraphics(); q.setColor(new java.awt.Color(g.c)); q.fillRect(vx, vy, vw, vh); }
  public void render(VertexBuffer v, IndexBuffer i, Appearance a, Transform t) {
    int n = ((TriangleStripArray) i).len.length * 4; float[][] s = new float[4][8];
    for (int k = 0; k < n; k += 4) {
      for (int j = 0; j < 4; j++) {
        int[] p = v.p.d, q = v.t.d, c = v.c.d; int e = k + j; float x = p[e * 3] * v.ps, y = p[e * 3 + 1] * v.ps;
        s[j][0] = vx + vw * (1 + m[0] * x + m[1] * y + m[3]) / 2; s[j][1] = vy + vh * (1 - (m[4] * x + m[5] * y + m[7])) / 2;
        s[j][2] = q[e * 2] * v.ts; s[j][3] = q[e * 2 + 1] * v.ts;
        for (int z = 0; z < 4; z++) s[j][4 + z] = c[e * 4 + z] & 255;
      }
      tri(s[0], s[1], s[2], a, false); tri(s[2], s[1], s[3], a, true);
    }
  }
  private void tri(float[] a, float[] b1, float[] c, Appearance ap, boolean skipEdge) {
    float d = (b1[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b1[1] - a[1]); if (Math.abs(d) < 1e-4) return;
    int x0 = Math.max(vx, (int) Math.floor(Math.min(a[0], Math.min(b1[0], c[0])))), x1 = Math.min(vx + vw - 1, (int) Math.ceil(Math.max(a[0], Math.max(b1[0], c[0]))));
    int y0 = Math.max(vy, (int) Math.floor(Math.min(a[1], Math.min(b1[1], c[1])))), y1 = Math.min(vy + vh - 1, (int) Math.ceil(Math.max(a[1], Math.max(b1[1], c[1]))));
    for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) {
      float px = x + .5f, py = y + .5f, u = ((px - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (py - a[1])) / d, v = ((b1[0] - a[0]) * (py - a[1]) - (px - a[0]) * (b1[1] - a[1])) / d;
      if (u < 0 || v < 0 || u + v > 1 || skipEdge && v == 0) continue;
      float w = 1 - u - v; int r = (int) (a[4] * w + b1[4] * u + c[4] * v), g = (int) (a[5] * w + b1[5] * u + c[5] * v), l = (int) (a[6] * w + b1[6] * u + c[6] * v), al = (int) (a[7] * w + b1[7] * u + c[7] * v);
      if (ap.t != null) {
        Image2D i = ap.t.i; int tx = Math.max(0, Math.min(i.w - 1, (int) ((a[2] * w + b1[2] * u + c[2] * v) * i.w))), ty = Math.max(0, Math.min(i.h - 1, (int) ((a[3] * w + b1[3] * u + c[3] * v) * i.h)));
        int q = ap.t.lin ? smooth(i, (a[2] * w + b1[2] * u + c[2] * v) * i.w - .5f, (a[3] * w + b1[3] * u + c[3] * v) * i.h - .5f) : i.px[ty * i.w + tx]; r = r * (q >> 16 & 255) / 255; g = g * (q >> 8 & 255) / 255; l = l * (q & 255) / 255; al = al * (q >>> 24) / 255;
      }
      if (al == 0) continue;
      int o = b.getRGB(x, y), k = ap.c.b == CompositingMode.ALPHA_ADD ? 255 : 255 - al;
      b.setRGB(x, y, Math.min(255, (r * al + (o >> 16 & 255) * k) / 255) << 16 | Math.min(255, (g * al + (o >> 8 & 255) * k) / 255) << 8 | Math.min(255, (l * al + (o & 255) * k) / 255));
    }
  }
  private static int smooth(Image2D i, float x, float y) {
    int X = (int) Math.floor(x), Y = (int) Math.floor(y), o = 0;
    for (int s = 0; s < 32; s += 8) {
      float r = 0;
      for (int k = 0; k < 4; k++) {
        int p = i.px[Math.max(0, Math.min(i.h - 1, Y + (k >> 1))) * i.w + Math.max(0, Math.min(i.w - 1, X + (k & 1)))];
        r += (p >>> s & 255) * ((k & 1) == 1 ? x - X : 1 - x + X) * (k > 1 ? y - Y : 1 - y + Y);
      }
      o |= (int) r << s;
    }
    return o;
  }
}
