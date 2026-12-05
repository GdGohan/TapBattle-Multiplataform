import java.io.*;

/* Pecas pequenas que o motor original espera do Android. Rede, loja e Bluetooth ficam desligados. */
final class GL10 { }
final class Conta {
  static String[] split(String s, String sep) {
    java.util.Vector v = new java.util.Vector();
    for (int a = 0, b; ; a = b + sep.length()) { b = s.indexOf(sep, a); if (b < 0) { v.addElement(s.substring(a)); break; } v.addElement(s.substring(a, b)); }
    String[] r = new String[v.size()]; v.copyInto(r); return r;
  }
  private static byte[] sjis;
  /** Texto do jogo: UTF-8 ou Shift_JIS (que muitos celulares nao conhecem; a tabela esta em /sjis). */
  static String text(byte[] d) {
    int n = 0, i, more = 0;
    while (n < d.length && d[n] != 0) n++;
    for (i = 0; i < n; i++) {
      int c = d[i] & 255;
      if (more > 0) { if (c >> 6 != 2) break; more--; } else if (c > 127) { more = c >> 5 == 6 ? 1 : c >> 4 == 14 ? 2 : c >> 3 == 30 ? 3 : 9; if (more == 9) break; }
    }
    if (i == n && more == 0) try { return new String(d, 0, n, "UTF-8"); } catch (Exception e) { }
    if (sjis == null) sjis = Utility.readDataRaw(null, "sjis");
    StringBuffer b = new StringBuffer(n);
    for (i = 0; i < n; i++) {
      int c = d[i] & 255;
      if (c >= 0xA1 && c < 0xE0) c += 0xFEC0;
      else if (c > 127 && i + 1 < n) { int q = ((c < 0xE0 ? c - 0x81 : c - 0xC1) * 192 + Math.max(0, (d[++i] & 255) - 0x40)) * 2; c = sjis != null && q + 1 < sjis.length ? (sjis[q] & 255) << 8 | sjis[q + 1] & 255 : '?'; }
      b.append((char) c);
    }
    return b.toString();
  }
  /** O CLDC nao tem Math.atan2. Erro menor que 0,3 grau. */
  static double atan2(double y, double x) {
    double a = Math.abs(x), b = Math.abs(y), z = a == 0 && b == 0 ? 0 : Math.min(a, b) / Math.max(a, b), r = z * (Math.PI / 4 + 0.273 * (1 - z));
    r = b > a ? Math.PI / 2 - r : r;
    if (x < 0) r = Math.PI - r;
    return y < 0 ? -r : r;
  }
}
final class Context { }
final class RectF { float left, top, right, bottom; float width() { return right - left; } float height() { return bottom - top; } }
final class ArrayList {
  private final java.util.Vector v = new java.util.Vector();
  void add(Object o) { v.addElement(o); }
  Object get(int i) { return v.elementAt(i); }
  int size() { return v.size(); }
  void clear() { v.removeAllElements(); }
}
final class GlobalWork {
  final GL10 gl = new GL10();
  final Context context = new Context();
  final View glview = new View();
  final KeyData keyData = new KeyData();
  final int[] build_version = { 2, 0, 0, 0, 0, 0 };
  String build_model = "";
  boolean bAppPause, bBackKey, bResume, bThreadActive = true, bSkip;
  float fScreenGameScale = 1, fScreenScale = 1;
  int iAppFree, iBluetoothOK, iSmapEnd, iLocale, iFrameScalWidth, iFrameScalHeight, iScreenBaseWidth, iScreenBaseHeight, iScreenDrawOffsetX, iScreenDrawOffsetY,
    iScreenOffsetX, iScreenOffsetY, iScreenScalWidth, iScreenScalHeight, iScreenScalWidthMax = 568;
}
final class View { void SmapStart() { } void BluetoothStart() { Utility.gw.iBluetoothOK = -1; } void startBrowser(String s) { } }
final class GlobalH {
  static final boolean isPriv = false;
  static final String[] dataFolder = { "common", "select0", "back", "back", "bobj", "bobj", "char", "chardemo", "charf", "effect", "demo_00", "demo_08", "font00", "card_preview", "gamedata", "text00", "card" };
}
final class Logue { static void StackTrace(Throwable e) { e.printStackTrace(); } }
final class PrivGameData { static GameData newGameDataInstance() { return new GameData(); } }
final class NewsData {
  NewsData(String s) { }
  boolean checkDate(int i) { return false; }
  String getDataURL() { return ""; }
  String getWebURL() { return ""; }
}
final class Downloader {
  private static final Downloader D = new Downloader();
  static Downloader getInstance() { return D; }
  void Clear() { } void SetAPI(int i) { } void SetURL(String s) { }
  byte[] GetData() { return null; }
  int GetSize() { return -1; }
  boolean isDownload() { return false; }
}
final class BluetoothManajer {
  private static final BluetoothManajer B = new BluetoothManajer();
  static BluetoothManajer getInstance() { return B; }
  static void clearInstance() { }
  static int u8(byte b) { return b & 255; }
  static int readShortLE(byte[] b, int o) { return b[o] & 255 | (b[o + 1] & 255) << 8; }
  static int readIntLE(byte[] b, int o) { return readShortLE(b, o) | readShortLE(b, o + 2) << 16; }
  void dispose() { } void reset() { } void clearData() { } void setData(byte[] b) { } void ReadStop(boolean b) { }
  byte[] getData() { return null; }
  byte[] getSendData() { return null; }
  int getReadDataSize() { return 0; }
  boolean isConnect() { return false; }
  boolean isServer() { return true; }
}
