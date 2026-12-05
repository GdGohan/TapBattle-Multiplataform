import java.io.DataInputStream;
import javax.microedition.m3g.*;

/** Texturas com paleta: 1 byte por ponto. No .pac fica so o numero; os pontos estao em /t/numero. */
final class AndroidGLTexture {
  private static final Texture2D[] all = new Texture2D[600];
  private static final StringTexture[] text = new StringTexture[600];
  private int id, width, height;

  static Texture2D get(int id) { return all[id]; }
  static int tint(int id, float v, int c) { return text[id] == null ? c : text[id].tint(v, c); }
  static int add(Image2D im, boolean smooth, StringTexture st) {
    for (int i = 1; i < all.length; i++) if (all[i] == null) {
      Texture2D t = new Texture2D(im);
      t.setFiltering(Texture2D.FILTER_BASE_LEVEL, smooth ? Texture2D.FILTER_LINEAR : Texture2D.FILTER_NEAREST);
      t.setWrapping(Texture2D.WRAP_CLAMP, Texture2D.WRAP_CLAMP); t.setBlending(Texture2D.FUNC_MODULATE);
      all[i] = t; text[i] = st; return i;
    }
    return 0;
  }
  static void free(int id) { all[id] = null; text[id] = null; }

  int GetImage() { return id; }
  int GetWidth() { return width; }
  int GetHeight() { return height; }
  void Dispose(GL10 gl) { if (id != 0) free(id); id = width = height = 0; }

  boolean loadTexture(GL10 gl, byte[] d, int p, int size, boolean smooth) {
    for (int go = 0; go < 2; go++) {
      try {
        DataInputStream in = new DataInputStream(getClass().getResourceAsStream("/t/" + ((d[p] & 255) << 8 | d[p + 1] & 255)));
        width = in.readShort(); height = in.readShort();
        int w = in.readShort(), h = in.readShort();
        byte[] pal = new byte[1024], px = new byte[w * h];
        in.readFully(pal); in.readFully(px); in.close();
        id = add(new Image2D(Image2D.RGBA, w, h, px, pal), false, null);
        return id != 0;
      } catch (OutOfMemoryError e) { System.gc(); } catch (Exception e) { break; }
    }
    width = height = 0; return false;
  }
}
