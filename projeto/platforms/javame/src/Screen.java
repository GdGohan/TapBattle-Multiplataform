import java.io.DataInputStream;
import java.io.IOException;
import java.io.InputStream;
import javax.microedition.lcdui.Canvas;
import javax.microedition.lcdui.Font;
import javax.microedition.lcdui.Graphics;
import javax.microedition.lcdui.Image;
import javax.microedition.lcdui.game.Sprite;
import javax.microedition.media.Manager;
import javax.microedition.media.Player;
import javax.microedition.rms.RecordStore;

/** Menus, desenho da luta, botoes e sons. 20 quadros por segundo; a luta anda 3 passos por quadro. */
final class Screen extends Canvas implements Runnable, Link.Dono {
  private static final int TITLE = 0, MENU = 1, PICK = 2, VS = 3, FIGHT = 4, PAUSE = 5, END = 6, HELP = 7, WAIT = 8, ESC = 512, NET = 3;
  private static final int TC = Graphics.TOP | Graphics.HCENTER, TL = Graphics.TOP | Graphics.LEFT, TR = Graphics.TOP | Graphics.RIGHT;
  private static final String[] NAME = {"Goku", "Kuririn", "Gohan", "Piccolo", "Vegeta", "Freeza", "Cell", "Trunks", "Majin Boo", "Goku SSJ3", "Gotenks", "Bardock", "Vegetto", "Lutador"};
  private static final String[] MENUS = {"Arcade", "Versus CPU", "Treino", "2 jogadores", "Controles", "Som", "Sair"};
  private static final String[] KEYS = {"4 e 6: andar", "2: pular", "8: defender", "5: atacar", "8+5: golpe forte", "7: energia", "9: golpe final", "1: carregar", "0: pausa"};
  private static final String[] SND = {"hit", "forte", "boom", "raio", "ki", "dash", "menu"};

  private final Tcb app;
  private volatile boolean on;
  private int k, ground, count, W, H, st, sel, tick, held, hits, mode, round, stageNo, best, scroll;
  private int[] ids;
  private final int[] who = new int[2], wins = new int[2], loaded = {-1, -1};
  private final Image[] img = new Image[2];
  private final short[][] rect = new short[2][];
  private final Player[] snd = new Player[SND.length];
  private Image back, fx, title, faces, buf;
  private short[] fxR, faceR;
  private Player song;
  private boolean mute, ready, playing;
  private Font f;
  private String err;
  /* dois jogadores: os dois aparelhos rodam a mesma luta e trocam so os botoes (a luta e deterministica) */
  private static final int ATRASO = 3;                                  // quadros entre apertar e valer, para esconder a rede
  private Rede net;
  private int outros;                                                   /* quantos lutadores o outro tem (-1 = ainda nao disse) */
  private int[] comuns;                                                 /* os que os dois JARs tem: so eles entram na luta em rede */
  private Link pronto;
  private volatile boolean desistiu;
  private int local, ra;                                                // 0: P1 (quem criou a sala); ra: semente do desenho
  private final int[] meus = new int[ATRASO + 1];
  private int frames;
  private String aviso;

  Screen(Tcb a) { app = a; setFullScreenMode(true); }
  synchronized void open() { if (!on) { on = true; new Thread(this).start(); } }
  void close() { on = false; music(false); soltar(); }
  public void ligado(Link l) { pronto = l; }
  public void desistiu() { desistiu = true; }
  private void soltar() { if (net != null) net.fechar(); net = null; }
  protected void hideNotify() { held = 0; if (st == FIGHT) hits |= ESC; }

  /* ---------------------------------------------------------------- recursos */
  private DataInputStream in(String n) { return new DataInputStream(getClass().getResourceAsStream("/" + n)); }
  private static short[] shorts(DataInputStream d, int n) throws IOException { short[] r = new short[n]; for (int i = 0; i < n; i++) r[i] = d.readShort(); return r; }
  private short[] rects(String n) throws IOException { DataInputStream d = in(n); short[] r = shorts(d, d.readShort() * 6); d.close(); return r; }

  private void boot() throws Exception {
    f = Font.getFont(Font.FACE_SYSTEM, Font.STYLE_BOLD, Font.SIZE_SMALL);
    DataInputStream d = in("g");
    k = d.readShort(); ground = d.readShort(); count = d.readShort(); ids = new int[count]; for (int i = 0; i < count; i++) ids[i] = d.readUnsignedByte();
    d.close();
    title = Image.createImage("/title.png"); back = Image.createImage("/st.png"); fx = Image.createImage("/fx.png"); faces = Image.createImage("/f.png");
    fxR = rects("fx"); faceR = rects("f");
    try { RecordStore r = RecordStore.openRecordStore("tcb", true); if (r.getNumRecords() > 0) { byte[] b = r.getRecord(1); best = b[0]; mute = b[1] != 0; } r.closeRecordStore(); } catch (Exception e) { }
    for (int i = 0; i < SND.length; i++) try {
      InputStream s = getClass().getResourceAsStream("/" + SND[i] + ".wav");
      if (s != null) { snd[i] = Manager.createPlayer(s, "audio/x-wav"); snd[i].realize(); snd[i].prefetch(); }
    } catch (Throwable e) { snd[i] = null; }
    try {
      InputStream s = getClass().getResourceAsStream("/luta.mid");
      if (s != null) { song = Manager.createPlayer(s, "audio/midi"); song.realize(); song.prefetch(); song.setLoopCount(-1); }
    } catch (Throwable e) { song = null; }
    ready = true;
  }

  /** Musica da luta: toca em laco, para nos menus e na pausa. */
  private void music(boolean p) {
    if (song == null || p == playing) return;
    playing = p;
    try { if (p) song.start(); else song.stop(); } catch (Exception e) { }
  }

  private void store() {
    try { RecordStore r = RecordStore.openRecordStore("tcb", true); byte[] b = {(byte) best, (byte) (mute ? 1 : 0)}; if (r.getNumRecords() == 0) r.addRecord(b, 0, 2); else r.setRecord(1, b, 0, 2); r.closeRecordStore(); } catch (Exception e) { }
  }

  private void play(int i) {
    if (mute || snd[i] == null) return;
    try { if (snd[i].getState() == Player.STARTED) return; snd[i].setMediaTime(0); } catch (Exception e) { }
    try { snd[i].start(); } catch (Exception e) { }
  }

  private void load(int p, int c) throws Exception {
    if (loaded[p] == c) return;
    int o = 1 - p;
    if (loaded[o] == c) { img[p] = img[o]; rect[p] = rect[o]; Fight.table[p] = Fight.table[o]; Fight.body[p] = Fight.body[o]; Fight.atk[p] = Fight.atk[o]; loaded[p] = c; return; }
    loaded[p] = -1; img[p] = null; rect[p] = Fight.body[p] = null; System.gc();
    DataInputStream d = in("c" + c);
    rect[p] = shorts(d, d.readShort() * 6); Fight.atk[p] = d.readShort(); Fight.table[p] = shorts(d, d.readShort()); Fight.body[p] = shorts(d, d.readShort());
    d.close();
    img[p] = Image.createImage("/c" + c + ".png"); loaded[p] = c;
  }

  /* ---------------------------------------------------------------- laco */
  public void run() {
    try {
      if (!ready) { repaint(); serviceRepaints(); boot(); }
      long next = System.currentTimeMillis();
      while (on) {
        synchronized (this) { update(); if (on) music(st == FIGHT && !mute); }
        repaint(); serviceRepaints();
        next += 50;
        long w = next - System.currentTimeMillis();
        if (w > 0) Thread.sleep(w); else { if (w < -200) next = System.currentTimeMillis(); Thread.yield(); }
      }
    } catch (Throwable e) { err = e.toString(); repaint(); }
  }

  private void go(int s) { st = s; sel = 0; scroll = 0; tick = 0; hits = 0; held = 0; }

  /** Ligacao feita ou desfeita: tratada aqui, na thread do jogo. */
  private void rede() {
    if (pronto != null) {
      Link l = pronto; pronto = null;
      net = new Rede(l); local = l.servidor ? 0 : 1; mode = NET;
      app.mostrar(this);
      net.enviar('T', count);                                           // troca as listas de lutadores
      for (int i = 0; i < count; i++) net.enviar('I', ids[i]);
      outros = -1; comuns = null;
      round = 0; go(WAIT);
    }
    if (desistiu) { desistiu = false; app.mostrar(this); go(MENU); }
    if (net != null && net.caiu()) { soltar(); if (st != END) { aviso = "A conexao caiu"; go(END); } }
  }

  /** Depois de escolher: espera o outro mandar o lutador dele. */
  private void esperar() {
    hits = 0;
    if (comuns == null) { listas(); return; }
    if (net.disponivel() < 2) return;
    int t = net.ler(), v = local(net.ler());
    if (t != 'C' || v < 0) { diferentes(); return; }
    who[1 - local] = v; stageNo = 0; go(VS);
  }

  /** Recebe a lista do outro e fica com os lutadores que os dois tem (a versao mais leve manda). */
  private void listas() {
    if (outros < 0) {
      if (net.disponivel() < 2) return;
      if (net.ler() != 'T') { diferentes(); return; }
      outros = net.ler();
    }
    if (net.disponivel() < 2 * outros) return;
    int[] t = new int[count];
    int n = 0;
    for (int i = 0; i < outros; i++) { net.ler(); int c = local(net.ler()); if (c >= 0 && n < count) t[n++] = c; }
    if (n == 0) { diferentes(); return; }
    comuns = new int[n]; System.arraycopy(t, 0, comuns, 0, n);
    go(PICK);
  }

  private void diferentes() { soltar(); aviso = "Versoes diferentes do jogo"; go(END); }
  private int local(int id) { for (int i = 0; i < count; i++) if (ids[i] == id) return i; return -1; }
  private boolean emRede() { return mode == NET && comuns != null; }
  private int quantos() { return emRede() ? comuns.length : count; }         /* itens da tela de escolha */
  private int lutador(int i) { return emRede() ? comuns[i] : i; }

  private void update() throws Exception {
    tick++;
    rede();
    if (st == WAIT) { if ((hits & ESC) != 0) { soltar(); go(MENU); } else esperar(); return; }
    if (st == FIGHT) { battle(); return; }
    if (st == VS) { if (tick == 2) { load(0, who[0]); load(1, who[1]); } if (tick > 30) begin(false); return; }
    int b = hits, n = st == MENU ? MENUS.length : st == PICK ? quantos() : st == PAUSE ? 2 : 1, col = st == PICK ? cols() : 1;
    hits = 0;
    if (b == 0) return;
    if ((b & Fight.UP) != 0) sel = (sel + n - col % n) % n;
    if ((b & Fight.DOWN) != 0) sel = (sel + col) % n;
    if (st == PICK && (b & Fight.LEFT) != 0) sel = (sel + n - 1) % n;
    if (st == PICK && (b & Fight.RIGHT) != 0) sel = (sel + 1) % n;
    boolean ok = (b & Fight.ATK) != 0, esc = (b & ESC) != 0;
    if (ok) play(6);
    if (st == TITLE || st == HELP) go(MENU);
    else if (st == MENU) {
      if (esc) go(TITLE);
      else if (ok && sel < 3) { mode = sel; round = 0; go(PICK); }
      else if (ok && sel == 3) { aviso = null; new Link(app, this).abrir(); }
      else if (ok && sel == 4) go(HELP);
      else if (ok && sel == 5) { mute = !mute; store(); }
      else if (ok) { on = false; app.quit(); }
    } else if (st == PICK) {
      if (esc) { if (round == 1) round = 0; else { soltar(); go(MENU); } }
      else if (ok && mode == NET) { who[local] = lutador(sel); net.enviar('C', ids[who[local]]); go(WAIT); }
      else if (ok) {
        who[round] = sel;
        if (round == 0 && mode == 1) round = 1; else { stageNo = 0; if (mode != 1) rival(); go(VS); }
      }
    } else if (st == PAUSE) { if (esc || ok && sel == 0) { st = FIGHT; sel = 0; held = 0; } else if (ok) go(MENU); }
    else if (ok || esc) {                                                 /* fim da luta */
      if (esc || mode != 0) { soltar(); aviso = null; go(MENU); }
      else if (wins[0] < 2) go(VS);                                       /* perdeu no arcade: tenta de novo */
      else if (++stageNo < rivals()) { rival(); go(VS); } else go(MENU);
    }
  }

  private int rivals() { return Math.max(1, count - 1); }
  private void rival() { who[1] = (who[0] + 1 + stageNo) % count; }

  private void begin(boolean next) {
    if (!next) { wins[0] = wins[1] = 0; if (song != null) try { song.setMediaTime(0); } catch (Exception e) { } }
    Fight.training = mode == 2; Fight.reset(next); go(FIGHT); round = wins[0] + wins[1] + 1;
    if (mode == NET) {                                                  // a mesma semente nos dois; botoes vazios cobrem o atraso
      if (!next) Fight.seed = 1;
      frames = 0;
      for (int i = 0; i < ATRASO; i++) net.botoes(0, 0);
    }
  }

  /** Um quadro da luta em rede: so anda quando os botoes do outro ja chegaram. */
  private boolean passoRede() {
    if (net.disponivel() < 2) return false;
    int b = hits; hits = 0;
    net.botoes((held | b) & 255, held & 255);
    meus[frames % meus.length] = ((held | b) & 255) << 8 | (held & 255);
    int r = net.ler() << 8 | net.ler();
    int m = frames < ATRASO ? 0 : meus[(frames - ATRASO) % meus.length];
    frames++;
    for (int i = 0; i < 3; i++) {
      int a = i < 2 ? m >> 8 : m & 255, o = i < 2 ? r >> 8 : r & 255;
      Fight.step(local == 0 ? a : o, local == 0 ? o : a);
    }
    return true;
  }

  private void battle() {
    if (mode == NET) {
      if ((hits & ESC) != 0) { soltar(); aviso = "Voce saiu da luta"; go(END); return; }
      if (tick < 34 || !passoRede()) { if (tick >= 34) tick--; return; }
      depois();
      return;
    }
    int b = hits, lv = mode == 0 ? Math.min(12, stageNo + 1) : 5;
    hits = 0;
    if ((b & ESC) != 0) { int t = tick; go(PAUSE); tick = t; return; }
    if (tick < 34) return;
    for (int i = 0; i < 3; i++) { Fight.step(held | b, mode == 2 ? 0 : Fight.cpu(1, lv)); if (i == 1) b = 0; }
    depois();
  }

  /** Sons, fim do round e fim da luta. */
  private void depois() {
    int s = Fight.sound; Fight.sound = 0;
    for (int i = 0; i < 6; i++) if ((s >> i & 1) != 0) { play(i); break; }
    if (Fight.over == 0) { sel = 0; return; }
    if (++sel < 60) return;
    if (Fight.over != 2) wins[0]++;
    if (Fight.over != 1) wins[1]++;
    if (wins[0] < 2 && wins[1] < 2) { begin(true); return; }
    if (mode == 0 && wins[0] >= 2 && stageNo + 1 > best) { best = stageNo + 1; store(); }
    go(END);
  }

  /* ---------------------------------------------------------------- botoes */
  private int map(int c) {
    switch (c) {
      case KEY_NUM1: return Fight.CHARGE;
      case KEY_NUM2: return Fight.UP;
      case KEY_NUM3: return Fight.RIGHT | Fight.UP;
      case KEY_NUM4: return Fight.LEFT;
      case KEY_NUM5: case -6: return Fight.ATK;
      case KEY_NUM6: return Fight.RIGHT;
      case KEY_NUM7: case KEY_STAR: return Fight.KI;
      case KEY_NUM8: return Fight.DOWN;
      case KEY_NUM9: case KEY_POUND: return Fight.ULT;
      case KEY_NUM0: case -7: case -8: case -11: return ESC;
    }
    int g = 0;
    try { g = getGameAction(c); } catch (Exception e) { }
    return g == UP ? Fight.UP : g == DOWN ? Fight.DOWN : g == LEFT ? Fight.LEFT : g == RIGHT ? Fight.RIGHT : g == FIRE ? Fight.ATK : 0;
  }
  protected void keyPressed(int c) { int m = map(c); held |= m & 255; hits |= m; }
  protected void keyReleased(int c) { held &= ~map(c); }

  /* tela de toque: na luta, quatro botoes embaixo; nos menus, toca no item */
  protected void pointerPressed(int x, int y) {
    int m = Fight.ATK;
    if (st == MENU || st == PAUSE) { int n = st == MENU ? MENUS.length : 2, i = (y - listY(n)) / row(); if (y < listY(n) || i >= n) return; sel = i; }
    else if (st == PICK) { int i = ((y - f.getHeight() - 4) / cell() + scroll) * cols() + x / cell(); if (i < 0 || i >= quantos() || x / cell() >= cols()) return; if (sel != i) { sel = i; return; } }
    else if (st == FIGHT) {
      if (y > H * 4 / 5) { int c = x * 4 / W; m = c == 0 ? Fight.DOWN : c == 1 ? Fight.CHARGE : c == 2 ? Fight.KI : Fight.ULT; }
      else m = y < H / 6 ? ESC : y < H / 3 ? Fight.UP : x < W / 4 ? Fight.LEFT : x > W * 3 / 4 ? Fight.RIGHT : Fight.ATK;
      held = m & 255;
    }
    hits |= m;
  }
  protected void pointerReleased(int x, int y) { held = 0; }

  /* ---------------------------------------------------------------- desenho */
  private int cols() { return W > H ? 7 : 4; }
  /** Celula da grade: encolhe para caber tudo, mas nunca abaixo de 2/3 do tamanho cheio; acima disso a grade rola. */
  private int cell() { int s = W / cols(); return Math.max(Math.min(s, (H - 2 * row()) / ((quantos() + cols() - 1) / cols())), s * 2 / 3); }
  private int visRows() { return Math.max(1, (H - 2 * row()) / cell()); }
  private void fitScroll() { int r = sel / cols(), v = visRows(); if (r < scroll) scroll = r; if (r >= scroll + v) scroll = r - v + 1; if (scroll < 0) scroll = 0; }
  private int row() { return f.getHeight() + 5; }
  private int listY(int n) { return st == MENU ? H - n * row() - 4 : (H - n * row()) / 2; }

  protected void sizeChanged(int w, int h) { buf = null; }
  protected void paint(Graphics s) {
    W = getWidth(); H = getHeight();
    Graphics g = s;
    if (!isDoubleBuffered()) { if (buf == null) buf = Image.createImage(W, H); g = buf.getGraphics(); }
    g.setClip(0, 0, W, H);
    if (err != null || !ready) { g.setColor(0); g.fillRect(0, 0, W, H); g.setColor(0xFFFFFF); g.drawString(err == null ? "Carregando..." : err, W / 2, H / 2, TC); }
    else { g.setFont(f); synchronized (this) { draw(g); } }
    if (g != s) s.drawImage(buf, 0, 0, TL);
  }

  private void text(Graphics g, String t, int x, int y, int color, int a) {
    g.setColor(0); g.drawString(t, x - 1, y, a); g.drawString(t, x + 1, y, a); g.drawString(t, x, y - 1, a); g.drawString(t, x, y + 1, a);
    g.setColor(color); g.drawString(t, x, y, a);
  }

  private void scenery(Graphics g, int cam, int base) {
    int w = back.getWidth(), y = base - ground, b = y + back.getHeight();
    if (y > 0) { g.setColor(0x1C86BE); g.fillRect(0, 0, W, y); }
    for (int x = -(cam % w); x < W; x += w) g.drawImage(back, x, y, TL);
    if (b < H) { g.setColor(0x7FB241); g.fillRect(0, b, W, H - b); }
  }

  /** Pedaco i de uma folha, com a origem (os pes, nos lutadores) em x, y. */
  private void piece(Graphics g, Image im, short[] r, int i, int x, int y, boolean flip) {
    i *= 6;
    int w = r[i + 2], h = r[i + 3];
    x = flip ? x - r[i + 4] - w : x + r[i + 4]; y += r[i + 5];
    if (x >= W || y >= H || x + w <= 0 || y + h <= 0) return;
    g.drawRegion(im, r[i], r[i + 1], w, h, flip ? Sprite.TRANS_MIRROR : Sprite.TRANS_NONE, x, y, TL);
  }
  private void label(Graphics g, int i, int y) { piece(g, fx, fxR, i, (W - fxR[i * 6 + 2]) / 2, y, false); }
  private String name(int c) { return ids[c] < NAME.length - 1 ? NAME[ids[c]] : "Lutador " + ids[c]; }

  private void panel(Graphics g, int y, int h) { g.setColor(0x0B3E66); g.fillRect(W / 12, y, W - W / 6, h); g.setColor(0x59C7F0); g.drawRect(W / 12, y, W - W / 6 - 1, h - 1); }

  private void list(Graphics g, String[] m) {
    int y = listY(m.length);
    panel(g, y - 3, m.length * row() + 5);
    for (int i = 0; i < m.length; i++) {
      if (i == sel) { g.setColor(0xD85A00); g.fillRect(W / 12 + 2, y + i * row() - 1, W - W / 6 - 4, row()); }
      text(g, m[i], W / 2, y + i * row() + 2, i == sel ? 0xFFE34D : 0xFFFFFF, TC);
    }
  }

  private void draw(Graphics g) {
    if (st == FIGHT || st == PAUSE) { arena(g); if (st == PAUSE) list(g, new String[] {"Continuar", "Sair da luta"}); return; }
    scenery(g, st == TITLE || st == MENU ? tick : 0, H * 4 / 5);
    int mid = H / 2;
    if (st == TITLE) { g.drawImage(title, W / 2, (H - title.getHeight()) / 2, TC); if (tick % 20 < 13) text(g, "Aperte 5", W / 2, H - row(), 0xFFFFFF, TC); }
    else if (st == MENU) {
      g.drawImage(title, W / 2, Math.min(4, listY(MENUS.length) - title.getHeight() - 2), TC);
      String[] m = new String[MENUS.length];
      for (int i = 0; i < m.length; i++) m[i] = i == 5 ? mute ? "Som: desligado" : "Som: ligado" : i == 0 && best > 0 ? "Arcade (recorde " + best + ")" : MENUS[i];
      list(g, m);
    } else if (st == HELP) { int y = (H - KEYS.length * row()) / 2; panel(g, y - 4, KEYS.length * row() + 8); for (int i = 0; i < KEYS.length; i++) text(g, KEYS[i], W / 2, y + i * row(), 0xFFFFFF, TC); }
    else if (st == PICK) pick(g);
    else if (st == WAIT) text(g, "Esperando o outro...", W / 2, mid, 0xFFFFFF, TC);
    else if (st == VS) {
      text(g, name(who[0]), W / 2, mid - 2 * row(), 0xFFD000, TC); text(g, "contra", W / 2, mid - row(), 0xFFFFFF, TC); text(g, name(who[1]), W / 2, mid, 0xFF7040, TC);
      if (mode == 0) text(g, "Luta " + (stageNo + 1) + " de " + rivals(), W / 2, mid + 2 * row(), 0xFFFFFF, TC);
    } else if (aviso != null) { text(g, aviso, W / 2, mid - row(), 0xFFE34D, TC); text(g, "5: menu", W / 2, mid + row(), 0xFFFFFF, TC);
    } else {
      boolean w = wins[mode == NET ? local : 0] >= 2;
      label(g, w ? 4 : 5, H / 3);
      text(g, mode != 0 ? "5: menu" : !w ? "5: tentar de novo" : stageNo >= rivals() - 1 ? "Arcade completo!" : "5: próxima luta", W / 2, mid, 0xFFFFFF, TC);
    }
  }

  private void pick(Graphics g) {
    text(g, round == 0 ? mode == NET ? local == 0 ? "Voce e o jogador 1" : "Voce e o jogador 2" : "Escolha o lutador" : "Escolha o rival", W / 2, 2, 0xFFFFFF, TC);
    fitScroll();
    int c = cols(), s = cell(), top = f.getHeight() + 4, x0 = (W - c * s) / 2, n = quantos(), rows = (n + c - 1) / c, vis = Math.min(visRows(), rows - scroll);
    for (int i = scroll * c; i < Math.min(n, (scroll + vis) * c); i++) {
      int x = x0 + i % c * s, y = top + (i / c - scroll) * s;
      g.setColor(i == sel ? 0xD85A00 : 0x0B3E66); g.fillRect(x + 1, y + 1, s - 2, s - 2);
      g.setClip(x + 1, y + 1, s - 2, s - 2);
      int q = lutador(i);
      piece(g, faces, faceR, q, x + (s - faceR[q * 6 + 2]) / 2, y + (s - faceR[q * 6 + 3]) / 2, false);
      g.setClip(0, 0, W, H);
      g.setColor(i == sel ? 0xFFE34D : 0x59C7F0); g.drawRect(x + 1, y + 1, s - 3, s - 3);
    }
    if (scroll > 0) text(g, "^", W - 6, top, 0xFFFFFF, TR);
    if (scroll + vis < rows) text(g, "v", W - 6, top + vis * s - f.getHeight(), 0xFFFFFF, TR);
    text(g, name(lutador(sel)) + (n > c * vis ? " " + (sel + 1) + "/" + n : ""), W / 2, Math.min(H - f.getHeight() - 2, top + vis * s + 4), 0xFFD000, TC);
  }

  private int acaso(int n) { ra = ra * 1103515245 + 12345; return ((ra >>> 16) & 32767) % n; }

  private void arena(Graphics g) {
    int world = Fight.WORLD * k >> 8, r = k / 8, base = H - (hasPointerEvents() ? H / 4 : H / 6);
    int cam = Math.max(0, Math.min(world - W, ((Fight.x[0] + Fight.x[1] >> 1) * k >> 16) - W / 2));
    int up = (-Math.min(Fight.y[0], Fight.y[1]) * k >> 16) - base / 3;
    if (up > 0) base += up;                                               /* a camera sobe com o pulo */
    int floor = base;
    if (Fight.shake > 0) base += (Fight.shake & 2) - 1;
    scenery(g, cam, base);
    for (int i = 0; i < 2; i++) {                                         /* quem ataca fica na frente */
      int p = Fight.mv[1] >= Fight.HIT1 ? i : 1 - i, x = (Fight.x[p] * k >> 16) - cam, y = base + (Fight.y[p] * k >> 16), m = Fight.mv[p];
      g.setColor(0x4A7A28); g.fillArc(x - r, floor - r / 6, r * 2, r / 3 + 1, 0, 360);
      if (m == Fight.CHARGING) for (int j = 0; j < 12; j++) {
        int a = acaso(r * 3) - r * 3 / 2, h = acaso(r * 2) + r;
        g.setColor(j % 3 == 0 ? 0xFFFFFF : 0xFFE95A); g.drawLine(x + a, y, x + a, y - h); g.drawLine(x + a + 1, y, x + a + 1, y - h * 2 / 3);
      }
      boolean flip = Fight.dir[p] < 0;
      if (m == Fight.FLY && Fight.vx[p] * Fight.dir[p] < 0) flip = !flip;
      piece(g, img[p], rect[p], Fight.pose(p), x, y, flip);
    }
    for (int p = 0; p < 2; p++) if (Fight.bt[p] != 0) {
      int n = rect[p].length / 6, x = (Fight.bx[p] * k >> 16) - cam, y = base + (Fight.by[p] * k >> 16), e = (Fight.bh[p] * k >> 16) - cam, h = k / 10 + (tick & 1) * 2;
      boolean fl = Fight.bd[p] < 0;
      if (Fight.bt[p] == 1) { piece(g, img[p], rect[p], n - 3, x, y, fl); continue; }
      int a = Math.max(-4, Math.min(x, e)), w = Math.min(W + 4, Math.max(x, e)) - a, c = ids[who[p]];
      if (w > 0) { g.setColor(c == 5 || c == 8 ? 0xD040E0 : c == 3 || c == 4 ? 0xFFD040 : 0x38A0FF); g.fillRect(a, y - h, w, h * 2); g.setColor(0xFFFFFF); g.fillRect(a, y - h * 3 / 5, w, h * 6 / 5); }
      piece(g, img[p], rect[p], n - 2, e, y, fl); piece(g, img[p], rect[p], n - 3, x, y, fl);
    }
    if (Fight.fxT > 0) { int i = Fight.fxKind * 6; piece(g, fx, fxR, Fight.fxKind, (Fight.fxX * k >> 16) - cam - fxR[i + 2] / 2, base + (Fight.fxY * k >> 16) - fxR[i + 3] / 2, false); }
    hud(g);
  }

  private void hud(Graphics g) {
    int s = k * 60 / 256, h = Math.max(3, k / 24), bw = W / 2 - s - f.stringWidth("99") / 2 - 6, third = H / 3;
    for (int p = 0; p < 2; p++) {
      int w = Fight.hp[p] * bw / Fight.HP, e = Fight.ki[p] * bw / Fight.KIMAX, x = p == 0 ? s + 2 : W - s - 2 - bw;
      piece(g, img[p], rect[p], rect[p].length / 6 - 1, p == 0 ? 0 : W, 1, p == 1);
      g.setColor(0); g.fillRect(x - 1, 3, bw + 2, h * 2 + 3); g.setColor(0x8A1010); g.fillRect(x, 4, bw, h);
      g.setColor(Fight.hp[p] < 250 ? 0xFF8A00 : 0x3BE04B); g.fillRect(p == 0 ? x + bw - w : x, 4, w, h);
      g.setColor(Fight.ki[p] >= Fight.KIMAX && (tick & 2) == 0 ? 0xFFFFFF : 0x35B6FF); g.fillRect(p == 0 ? x + bw - e : x, 5 + h, e, h);
      for (int i = 0; i < 2; i++) { g.setColor(i < wins[p] ? 0xFFD000 : 0x333333); g.fillArc(p == 0 ? x + bw - h - i * (h + 4) : x + i * (h + 4), 8 + h * 2, h + 1, h + 1, 0, 360); }
      if (Fight.combo[p] > 1) text(g, Fight.combo[p] + " HITS", p == 0 ? 4 : W - 4, H / 5, 0xFFD000, p == 0 ? TL : TR);
    }
    text(g, mode == 2 ? "--" : String.valueOf((Fight.clock + 59) / 60), W / 2, 2, 0xFFFFFF, TC);
    if (Fight.over != 0) label(g, Fight.clock <= 0 ? 6 : 2, third);
    else if (tick < 18) {
      int r = Math.min(3, round), a = fxR[7 * 6 + 2], b = fxR[(7 + r) * 6 + 2];
      if (r == 3) label(g, 10, third); else { piece(g, fx, fxR, 7, (W - a - b) / 2, third, false); piece(g, fx, fxR, 7 + r, (W + a - b) / 2, third, false); }
    } else if (tick < 38) label(g, 3, third);
    if (Fight.clashT > 0) {
      int m = W / 2 + Fight.clash * W / 250, y = H / 4 + row();
      text(g, "Aperte 5 sem parar!", W / 2, H / 4, 0xFFE34D, TC);
      g.setColor(0x38A0FF); g.fillRect(W / 10, y, m - W / 10, h * 2); g.setColor(0xFF5030); g.fillRect(m, y, W * 9 / 10 - m, h * 2);
    }
    if (hasPointerEvents()) for (int i = 0; i < 4; i++) {
      g.setColor(0x0B3E66); g.fillRect(i * W / 4 + 2, H * 4 / 5 + 2, W / 4 - 4, H / 5 - 4); g.setColor(0x59C7F0); g.drawRect(i * W / 4 + 2, H * 4 / 5 + 2, W / 4 - 5, H / 5 - 5);
      text(g, i == 0 ? "Defesa" : i == 1 ? "Carga" : i == 2 ? "Ki" : "Final", i * W / 4 + W / 8, H * 9 / 10 - f.getHeight() / 2, 0xFFFFFF, TC);
    }
  }
}
