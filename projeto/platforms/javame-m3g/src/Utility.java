import java.io.*;
import javax.microedition.rms.RecordStore;

/** Arquivos do jogo: leitura de dentro do JAR; o save fica na memoria do celular (RMS). */
final class Utility {
  static GlobalWork gw;
  private static byte[] save;

  static String InttoString(int len, int v) { String b = "0000000000000000" + v; return b.substring(b.length() - len); }
  static boolean checkFile(Context c, String n) {
    InputStream in = gw.getClass().getResourceAsStream("/" + n);
    if (in == null) return false;
    try { in.close(); } catch (IOException e) { }
    return true;
  }
  static byte[] getBytes(InputStream in) throws IOException {
    byte[] d = new byte[Math.max(in.available(), 4096)];
    int n = 0, k;
    while ((k = in.read(d, n, d.length - n)) >= 0) {
      n += k;
      if (n == d.length) { int x = in.read(); if (x < 0) break; byte[] e = new byte[n + Math.max(n / 2, 4096)]; System.arraycopy(d, 0, e, 0, n); e[n++] = (byte) x; d = e; }
    }
    in.close();
    if (n == d.length) return d;
    byte[] e = new byte[n]; System.arraycopy(d, 0, e, 0, n); return e;
  }
  static byte[] readDataRaw(Context c, String n) {
    if (n.equals("save.bin") && save == null) {
      try { RecordStore r = RecordStore.openRecordStore("tcb", false); save = r.getRecord(1); r.closeRecordStore(); } catch (Exception e) { }
    }
    if (n.equals("save.bin") && save != null) { byte[] d = new byte[save.length]; System.arraycopy(save, 0, d, 0, d.length); return d; }
    InputStream in = gw.getClass().getResourceAsStream("/" + n);
    try {
      byte[] d = in == null ? null : getBytes(in);
      if (d != null && n.equals("save.bin")) d[4] = 1;                 // primeira vez: direcional e botoes, que as teclas usam
      return d;
    } catch (IOException e) { return null; }
  }
  static byte[] readDataFile(Context c, String n) { return readDataRaw(c, n); }
  static byte[] readDataFile(Context c, String n, int off, int size) {
    byte[] d = readDataRaw(c, n), r = new byte[size];
    if (d != null && off < d.length) System.arraycopy(d, off, r, 0, Math.min(size, d.length - off));
    return r;
  }
  static boolean writeDataFile(Context c, String n, byte[] d, boolean sd) { return writeDataFile(n, d, 0, d.length, 0, sd); }
  static boolean writeDataFile(String n, byte[] d, int from, int len, int to, boolean sd) {
    if (!n.equals("save.bin")) return false;
    len = Math.min(len, d.length - from);
    if (save == null || save.length < to + len) { byte[] s = new byte[to + len]; if (save != null) System.arraycopy(save, 0, s, 0, save.length); save = s; }
    System.arraycopy(d, from, save, to, len);
    try {
      RecordStore r = RecordStore.openRecordStore("tcb", true);
      if (r.getNumRecords() == 0) r.addRecord(save, 0, save.length); else r.setRecord(1, save, 0, save.length);
      r.closeRecordStore(); return true;
    } catch (Exception e) { return false; }
  }
  static boolean deleteFile(Context c, String n) { return false; }
  static byte[] http2data(String s) throws Exception { return new byte[] { 49 }; }   // sem rede: "nada novo"
  static int getPackPos(byte[] d, int no, int off) {
    int n = d[off] & 255 | (d[off + 1] & 255) << 8, p = off + 2 + (no << 3);
    return (d[p] & 255 | (d[p + 1] & 255) << 8 | (d[p + 2] & 255) << 16 | (d[p + 3] & 255) << 24) + (n << 3) + 2 + off;
  }
}
