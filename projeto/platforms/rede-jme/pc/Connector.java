package javax.microedition.io;
import java.io.*;
import java.net.*;

/** PC: socket:// e um socket de verdade; btspp:// vira TCP na porta 5191, para testar dois jogos na mesma maquina. */
public class Connector {
  public static Connection open(String url) throws IOException {
    if (url.startsWith("btspp://localhost")) return server(5191);
    if (url.startsWith("socket://:")) return server(Integer.parseInt(url.substring(10)));
    String[] a = url.substring(url.indexOf("//") + 2).split(":");
    for (int i = 0; ; i++) {
      try { return stream(new Socket(a[0], Integer.parseInt(a[1]))); }
      catch (ConnectException e) { if (i == 100) throw e; try { Thread.sleep(100); } catch (InterruptedException x) { } }
    }
  }
  private static ServerSocketConnection server(int port) throws IOException {
    final ServerSocket s = new ServerSocket(port);
    return new ServerSocketConnection() {
      public StreamConnection acceptAndOpen() throws IOException { return stream(s.accept()); }
      public String getLocalAddress() { return "127.0.0.1"; }
      public void close() throws IOException { s.close(); }
    };
  }
  private static StreamConnection stream(final Socket s) {
    return new StreamConnection() {
      public InputStream openInputStream() throws IOException { return s.getInputStream(); }
      public OutputStream openOutputStream() throws IOException { return s.getOutputStream(); }
      public void close() throws IOException { s.close(); }
    };
  }
}
