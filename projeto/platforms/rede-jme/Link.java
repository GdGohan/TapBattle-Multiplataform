import java.io.*;
import javax.microedition.io.*;
import javax.microedition.lcdui.*;
import javax.microedition.midlet.MIDlet;

/** Conexao entre dois celulares, por Bluetooth (JSR-82) ou Wi-Fi (socket), usada pelas duas versoes JavaME.
 *  Mostra uma lista, conecta numa thread e entrega os canais. A classe do Bluetooth so e carregada se o celular tiver a API. */
final class Link implements Runnable, CommandListener {
  interface Dono { void ligado(Link l); void desistiu(); }
  static final int PORTA = 5190;
  private static final boolean PT;
  static { String l = System.getProperty("microedition.locale"); PT = l == null || l.startsWith("pt"); }

  InputStream in;
  OutputStream out;
  boolean servidor;
  private final Dono dono;
  private final Display tela;
  private final boolean bt = System.getProperty("bluetooth.api.version") != null;
  private final Command ok = new Command("OK", Command.OK, 1), volta = new Command(tr("Voltar", "Back"), Command.BACK, 2);
  private List lista;
  private TextBox ip;
  private StreamConnection con;
  private Connection espera;
  private volatile boolean fim;
  private int modo;                                                 // 0/1: Bluetooth criar/entrar; 2/3: Wi-Fi criar/entrar

  private static String tr(String pt, String en) { return PT ? pt : en; }

  Link(MIDlet m, Dono d) { dono = d; tela = Display.getDisplay(m); }

  void abrir() {
    lista = new List(tr("Dois jogadores", "Two players"), Choice.IMPLICIT);
    if (bt) { lista.append(tr("Bluetooth: criar sala", "Bluetooth: host"), null); lista.append(tr("Bluetooth: entrar", "Bluetooth: join"), null); }
    lista.append(tr("Wi-Fi: criar sala", "Wi-Fi: host"), null);
    lista.append(tr("Wi-Fi: entrar", "Wi-Fi: join"), null);
    lista.addCommand(volta); lista.setCommandListener(this);
    tela.setCurrent(lista);
  }

  public void commandAction(Command c, Displayable d) {
    if (c == volta) { fechar(); dono.desistiu(); return; }
    if (d == lista) {
      modo = lista.getSelectedIndex() + (bt ? 0 : 2);
      if (modo == 3) {
        ip = new TextBox(tr("IP do outro celular", "Other phone's IP"), "192.168.", 32, TextField.ANY);
        ip.addCommand(ok); ip.addCommand(volta); ip.setCommandListener(this); tela.setCurrent(ip);
      } else comecar();
    } else if (d == ip) comecar();
  }

  private void aviso(String s) {
    Form f = new Form(tr("Dois jogadores", "Two players"));
    f.append(s); f.addCommand(volta); f.setCommandListener(this); tela.setCurrent(f);
  }

  private void comecar() {
    servidor = modo == 0 || modo == 2;
    aviso(servidor ? tr("Esperando o outro jogador...", "Waiting for the other player...") : tr("Procurando...", "Searching..."));
    new Thread(this).start();
  }

  public void run() {
    try {
      if (modo == 0) {
        espera = LinkBt.servidor();
        con = ((StreamConnectionNotifier) espera).acceptAndOpen();
      } else if (modo == 1) {
        String url = LinkBt.procurar();
        if (url == null) throw new IOException(tr("nenhuma sala encontrada", "no room found"));
        con = (StreamConnection) Connector.open(url);
      } else if (modo == 2) {
        ServerSocketConnection s = (ServerSocketConnection) Connector.open("socket://:" + PORTA);
        espera = s;
        aviso(tr("Esperando. No outro celular, digite: ", "Waiting. On the other phone type: ") + s.getLocalAddress());
        con = (StreamConnection) s.acceptAndOpen();
      } else con = (StreamConnection) Connector.open("socket://" + ip.getString().trim() + ":" + PORTA);
      if (fim) { fechar(); return; }
      out = con.openOutputStream(); in = con.openInputStream();
      try { if (espera != null) espera.close(); } catch (IOException e) { }
      dono.ligado(this);
    } catch (Throwable e) {
      if (!fim) aviso(tr("Nao conectou: ", "Could not connect: ") + e.getMessage());
    }
  }

  void fechar() {
    fim = true;
    try { if (espera != null) espera.close(); } catch (Exception e) { }
    try { if (in != null) in.close(); } catch (Exception e) { }
    try { if (out != null) out.close(); } catch (Exception e) { }
    try { if (con != null) con.close(); } catch (Exception e) { }
  }
}
