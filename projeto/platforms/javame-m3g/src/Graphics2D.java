import javax.microedition.m3g.*;

/** O mesmo Graphics2D do jogo original, desenhando com M3G. Junta ate 64 retangulos por chamada. */
final class Graphics2D {
  private static final int N = 64;
  private static final float RAD = 0.017453292f;
  private static Graphics2D self;
  int iFlashCount;
  private final short[] pos = new short[N * 12], uv = new short[N * 8];
  private final byte[] col = new byte[N * 16];
  private final float[] w = new float[8];
  private final VertexArray va = new VertexArray(N * 4, 3, 2), ta = new VertexArray(N * 4, 2, 2), ca = new VertexArray(N * 4, 4, 1);
  private final VertexBuffer vb = new VertexBuffer();
  private final TriangleStripArray[] strips = new TriangleStripArray[7];
  private final Appearance ap = new Appearance();
  private final CompositingMode[] modes = new CompositingMode[2];
  private final Background black = new Background();
  private int n, tex = -1, mode, glColor = -1, color = -1;
  private float sx = 1, sy = 1, tx, ty;
  private Graphics3D g3;

  static Graphics2D getInstance() { if (self == null) self = new Graphics2D(); return self; }

  private Graphics2D() {
    for (int i = 0; i < 7; i++) {
      int[] len = new int[1 << i];
      for (int k = 0; k < len.length; k++) len[k] = 4;
      strips[i] = new TriangleStripArray(0, len);
    }
    for (int i = 0; i < 2; i++) {
      modes[i] = new CompositingMode();
      modes[i].setBlending(i == 0 ? CompositingMode.ALPHA : CompositingMode.ALPHA_ADD);
      modes[i].setDepthTestEnable(false); modes[i].setDepthWriteEnable(false);
    }
    PolygonMode p = new PolygonMode();
    p.setCulling(PolygonMode.CULL_NONE);
    ap.setPolygonMode(p); ap.setCompositingMode(modes[0]);
    vb.setPositions(va, 0.25f, null); vb.setTexCoords(0, ta, 1 / 8192f, null); vb.setColors(ca);
    black.setColor(0); black.setDepthClearEnable(false);
  }

  /** Liga o desenho ao quadro atual da tela. */
  void begin(Graphics3D g) { g3 = g; n = 0; }
  void Init() { }
  void dispose() { }
  void clear(GL10 gl) { n = 0; if (g3 != null) g3.clear(black); }
  void clearMatrix(GL10 gl) { sx = sy = 1; tx = ty = 0; }
  void setMatrix(GL10 gl, int zx, int zy, int zz, int x, int y, int z) { tx += sx * x; ty += sy * y; sx *= zx / 100f; sy *= zy / 100f; }

  void drawMode(GL10 gl, int m) {
    m = m == 1 ? 1 : m == 2 ? mode : 0;
    if (m != mode) { flash(gl); mode = m; ap.setCompositingMode(modes[m]); }
  }
  void setColorGl(GL10 gl, int r, int g, int b, int a) { glColor = a << 24 | r << 16 | g << 8 | b; }
  void setColor(GL10 gl, int r, int g, int b, int a) { color = a << 24 | r << 16 | g << 8 | b; }

  void flash(GL10 gl) {
    if (n == 0) return;
    int k = 0;
    while (1 << k < n) k++;
    for (int i = n * 12; i < 12 << k; i++) pos[i] = 0;
    int c = 4 << k;
    va.set(0, c, pos); ta.set(0, c, uv); ca.set(0, c, col);
    ap.setTexture(0, tex > 0 ? AndroidGLTexture.get(tex) : null);
    if (g3 != null && (tex <= 0 || AndroidGLTexture.get(tex) != null)) g3.render(vb, strips[k], ap, null);
    iFlashCount++; n = 0;
  }

  private void quad(int t, float u, float v, float u2, float v2, int c) {
    if (t != tex || n == N) { flash(null); tex = t; }
    int p = n * 12, q = n * 8, r = n * 16;
    for (int i = 0; i < 4; i++) {                                  // tira: 0, 1, 3, 2
      int k = i < 2 ? i : 5 - i;
      pos[p] = clip((tx + sx * w[k * 2]) * 4); pos[p + 1] = clip((ty + sy * w[k * 2 + 1]) * 4); pos[p + 2] = 0; p += 3;
      uv[q++] = clip((k < 2 ? u : u2) * 8192); uv[q++] = clip((k == 0 || k == 3 ? v : v2) * 8192);
      col[r++] = (byte) (c >> 16); col[r++] = (byte) (c >> 8); col[r++] = (byte) c; col[r++] = (byte) (c >>> 24);
    }
    n++;
  }
  private static short clip(float f) { return (short) (f > 32767 ? 32767 : f < -32767 ? -32767 : f); }

  private void rect(float x, float y, float x2, float y2) { w[0] = w[2] = x; w[4] = w[6] = x2; w[1] = w[7] = -y; w[3] = w[5] = -y2; }

  void drawFillRect(GL10 gl, int x, int y, int ww, int h) { rect(x, y, x + ww, y + h); quad(0, 0, 0, 0, 0, color); }

  void drawTexture(GL10 gl, int t, int x, int y, int ww, int h, float u, float v, float uw, float vh) {
    rect(x, y, x + ww, y + h); quad(t, u, v, u + uw, v + vh, AndroidGLTexture.tint(t, v, glColor));
  }

  void drawTexture(GL10 gl, int t, int[] p, float[] c) {
    for (int i = 0; i < 6; i++) w[i] = p[i];
    w[6] = p[8]; w[7] = p[9];
    quad(t, c[0], c[1], c[4], c[5], glColor);
  }

  void drawTexture(GL10 gl, int t, int dx, int dy, int x, int y, int ww, int h, float u, float v, float uw, float vh, int flip, int rot, float zx, float zy) {
    if (ww == 0 || h == 0) return;
    boolean fh = (flip & 1) != 0, fv = (flip & 2) != 0;
    float pw = ww * zx, ph = h * zy, l = fh ? x + pw : x, r = fh ? x : x + pw, a = fv ? y + ph : y, b = fv ? y : y + ph;
    w[0] = w[2] = l; w[4] = w[6] = r; w[1] = w[7] = a; w[3] = w[5] = b;
    float s = 0, c = 1;
    if (rot != 0) { float g = (fh ? 360 - rot % 360 : rot % 360) * RAD; s = (float) Math.sin(g); c = (float) Math.cos(g); }
    float ox = fh ? pw : 0, oy = fv ? ph : 0;
    for (int i = 0; i < 8; i += 2) {
      float px = w[i], py = w[i + 1];
      if (rot != 0) { px -= ox; py -= oy; float q = px * c - py * s + ox; py = py * c + px * s + oy; px = q; }
      w[i] = dx + px; w[i + 1] = -(dy + py);
    }
    quad(t, u, v, u + uw, v + vh, AndroidGLTexture.tint(t, v, glColor));
  }
}
