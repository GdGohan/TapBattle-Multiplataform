import java.io.IOException;

/** Canal da luta em dois: uma thread le o que chega, para o jogo nunca ficar parado esperando. */
final class Rede implements Runnable {
  private final Link link;
  private final byte[] fila = new byte[256];
  private int ini, n;
  private boolean fim;

  Rede(Link l) { link = l; new Thread(this).start(); }

  public void run() {
    try {
      for (int b; (b = link.in.read()) >= 0; )
        synchronized (this) { if (n == fila.length) break; fila[(ini + n++) & 255] = (byte) b; }
    } catch (IOException e) { }
    synchronized (this) { fim = true; }
  }
  synchronized int disponivel() { return n; }
  synchronized int ler() { if (n == 0) return -1; int b = fila[ini] & 255; ini = (ini + 1) & 255; n--; return b; }
  synchronized boolean caiu() { return fim && n < 2; }

  private void par(int a, int b) {
    try { link.out.write(a); link.out.write(b); link.out.flush(); } catch (IOException e) { synchronized (this) { fim = true; n = 0; } }
  }
  void enviar(int tipo, int valor) { par(tipo, valor); }
  void botoes(int toque, int segurado) { par(toque, segurado); }
  void fechar() { link.fechar(); }
}
