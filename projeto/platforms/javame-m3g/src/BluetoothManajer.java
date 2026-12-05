import java.io.IOException;

/** O ConnectionManajer do jogo sobre o Link (Bluetooth ou Wi-Fi): cada lado manda um pacote de 90 bytes e espera o do outro. */
final class BluetoothManajer extends Thread {
  private static BluetoothManajer inst;
  private Link link;
  private final byte[] write = new byte[90], read = new byte[4096];
  private volatile boolean pending, sent, got, stop, cancel, connected = true;
  private boolean hasData;
  private int pos;

  static BluetoothManajer getInstance() { if (inst == null) inst = new BluetoothManajer(); return inst; }
  static void clearInstance() { if (inst != null) inst.dispose(); inst = null; }

  /** Antes da partida os dois trocam os lutadores que tem no JAR e ficam so com os comuns (a versao mais leve manda). */
  void ligar(Link l, int meus) {
    link = l;
    try {
      for (int i = 0; i < 32; i += 8) link.out.write(meus >> i);
      link.out.flush();
      int outro = 0;
      for (int i = 0; i < 32; i += 8) outro |= link.in.read() << i;
      TCBManajer.bitsComuns = meus & outro;
    } catch (IOException e) { connected = false; return; }
    start();
  }

  public void run() {
    try {
      while (!cancel) {
        if (pending) { pending = false; link.out.write(write); link.out.flush(); sent = true; got = false; }
        if (!stop && sent && !got) {
          int n = link.in.read(read, pos, read.length - pos);
          if (n < 0) break;
          pos += n;
          if (n > 0 && pos % 90 == 0) { sent = false; got = true; }          // o pacote pode chegar em pedacos
        } else Thread.sleep(5);
      }
    } catch (Exception e) { }
    connected = false;
  }

  void dispose() { cancel = true; if (link != null) link.fechar(); try { join(); } catch (InterruptedException e) { } stop = false; TCBManajer.bitsComuns = -1; }
  void reset() {
    try { if (link != null) { int n = link.in.available(); if (n > 0) link.in.read(new byte[n]); } } catch (IOException e) { }
    pending = sent = got = false; pos = 0;
  }
  void clearData() { got = false; pos = 0; }
  void ReadStop(boolean b) { stop = b; }
  void setData(byte[] b) { pending = false; System.arraycopy(b, 0, write, 0, Math.min(b.length, 90)); hasData = true; pending = true; }
  byte[] getData() { return got ? read : null; }
  byte[] getSendData() { return hasData ? write : null; }
  int getReadDataSize() { return pos; }
  boolean isConnect() { return connected; }
  boolean isServer() { return link != null && link.servidor; }

  static int u8(byte b) { return b & 255; }
  static int readShortLE(byte[] b, int o) { return b[o] & 255 | (b[o + 1] & 255) << 8; }
  static int readIntLE(byte[] b, int o) { return readShortLE(b, o) | readShortLE(b, o + 2) << 16; }
}
