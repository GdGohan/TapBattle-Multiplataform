import javax.microedition.lcdui.*;
import javax.microedition.m3g.*;
import javax.microedition.midlet.MIDlet;

/** Tela: chama o motor original e liga teclas e toque a ele. O jogo tem 480x320 pontos e e girado em celulares de tela em pe. */
final class Screen extends Canvas implements Runnable, Link.Dono {
  private static Screen self;
  private final GlobalWork gw = new GlobalWork();
  private final TCBManajer tm = new TCBManajer();
  private final MIDlet app;
  private final Camera cam = new Camera();
  private Graphics3D g3;
  private boolean rot, ready;
  private volatile boolean run;
  private int vw, vh, vx, vy, keys, steps = 1, cx = 240, cy = 160, cursor;
  private long last;

  Screen(MIDlet m) { app = m; self = this; Utility.gw = gw; setFullScreenMode(true); }

  // --- dois jogadores: o motor chama conectar() e espera gw.iBluetoothOK virar 1 (ligado) ou -1 (desistiu) ---
  static void conectar() { self.gw.iBluetoothOK = 0; new Link(self.app, self).abrir(); }
  public void ligado(Link l) {
    TCBManajer.bitsComuns = -1;
    int meus = 0;
    for (int i = 0; i < 32; i++) if (tm.CheckCharctorFiles(gw, i)) meus |= 1 << i;
    BluetoothManajer.getInstance().ligar(l, meus);
    keys = 0; Display.getDisplay(app).setCurrent(this); gw.iBluetoothOK = 1; }
  public void desistiu() { keys = 0; Display.getDisplay(app).setCurrent(this); gw.iBluetoothOK = -1; }

  void open() { if (!run) { run = true; new Thread(this).start(); } }
  void close() { run = false; SoundEffect.getInstance().stopBgm(); }
  protected void hideNotify() { keys = 0; for (int i = 0; i < 5; i++) gw.keyData.Clear(i); }

  private void init() {
    int w = getWidth(), h = getHeight();
    rot = h > w;
    int a = rot ? h : w, b = rot ? w : h, vb;
    vb = Math.min(b, a * 320 / 480);                              // telas 4:3 ganham faixas em cima e embaixo
    int lw = a * 320 / vb;
    if (lw > 568) { lw = 568; a = vb * 568 / 320; }
    vw = rot ? vb : a; vh = rot ? a : vb; vx = (w - vw) / 2; vy = (h - vh) / 2;
    gw.iScreenBaseWidth = a; gw.iScreenBaseHeight = vb; gw.fScreenScale = 320f / vb;
    gw.iScreenScalWidth = lw; gw.iScreenScalHeight = 320; gw.fScreenGameScale = lw / 480f;
    gw.iScreenOffsetX = (lw - 480) / 2; gw.iScreenDrawOffsetX = gw.iScreenOffsetX - lw / 2; gw.iScreenDrawOffsetY = -160;
    float x = 2f / lw, y = 2f / 320;
    float[] m = rot ? new float[] { 0, y, 0, 0, -x, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 } : new float[] { x, 0, 0, 0, 0, y, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
    Transform t = new Transform(); t.set(m); cam.setGeneric(t);
    g3 = Graphics3D.getInstance();
    gw.bResume = true;
    ready = tm.Init(gw);
  }

  public void run() {
    boolean fixed = System.getProperty("tcb.teste") != null;        // teste no PC: sempre 2 passos por quadro
    while (run) {
      repaint(); serviceRepaints();
      long t = System.currentTimeMillis(), d = t - last;
      if (d < 16 && !fixed) { try { Thread.sleep(16 - d); } catch (InterruptedException e) { } t = System.currentTimeMillis(); d = t - last; }
      steps = fixed ? 2 : d > 66 ? 4 : d < 24 ? 1 : (int) (d * 60 + 500) / 1000;   // a luta anda a 60 passos por segundo, mesmo com menos quadros
      last = t;
      if (!gw.bThreadActive) { run = false; app.notifyDestroyed(); }
    }
  }

  protected void paint(Graphics g) {
    if (g3 == null) { g.setColor(0); g.fillRect(0, 0, getWidth(), getHeight()); init(); last = System.currentTimeMillis(); return; }
    if (!ready) return;
    for (int i = 1; i < steps; i++) { input(); if (Modos.tela == 0) { gw.bSkip = true; tm.Run(gw); } }
    input(); gw.bSkip = false;
    g.setColor(0); g.fillRect(0, 0, getWidth(), getHeight());
    g3.bindTarget(g);
    try {
      g3.setViewport(vx, vy, vw, vh); g3.setCamera(cam, null); g3.resetLights();
      Graphics2D.getInstance().begin(g3);
      if (Modos.tela != 0) Modos.desenhar(gw); else tm.Run(gw);     // Torneio e Mission 100: o motor espera a escolha
    } finally { Graphics2D.getInstance().begin(null); g3.releaseTarget(); }
    if (cursor > 0 && Modos.tela == 0) {
      int px = (cx + gw.iScreenOffsetX) * gw.iScreenBaseWidth / gw.iScreenScalWidth, py = cy * gw.iScreenBaseHeight / 320;
      int x = vx + (rot ? vw - py : px), y = vy + (rot ? px : py);
      g.setColor(0); g.fillArc(x - 6, y - 6, 13, 13, 0, 360); g.setColor(0xffd800); g.fillArc(x - 4, y - 4, 9, 9, 0, 360);
    }
  }

  // --- teclas: na luta viram toques no direcional e nos botoes; nos menus movem um cursor ---
  private static final int UP = 1, DOWN = 2, LEFT = 4, RIGHT = 8, HIT = 16, KI = 32, B3 = 64, B4 = 128, B5 = 256, FACE = 512;
  private int old;
  private boolean hold;                                             // depois das telas dos modos: espera soltar as teclas
  // paineis do choque e da disputa de poder: cada tecla apertada vale um toque (as mesmas regras de Utility.panelHit/panelTap do jogo)
  private static int pend, age;
  static boolean panelTap() { if (pend == 0) return false; pend &= pend - 1; return true; }
  static boolean panelHit(int kind) {
    if (pend == 0) return false;
    int m = pend & (kind == 0 ? HIT | B3 : KI | B4);
    if (m == 0) {
      for (TCB t = TCBManajer.tcbHead.next; t != null; t = t.next) if (t.md == 625 && t._work[7] != kind) return false;
      m = pend;
    }
    pend &= ~(m & -m); return true;
  }
  private void touch(int id, boolean on, boolean was, int x, int y) { if (on) gw.keyData.Set(x, y, was ? 0 : 1, id); else if (was) gw.keyData.Clear(id); }
  private void input() {
    if (Modos.tela != 0) {
      int e = keys & ~old;
      if ((e & UP) != 0) Modos.tecla(1); else if ((e & DOWN) != 0) Modos.tecla(2); else if ((e & LEFT) != 0) Modos.tecla(3); else if ((e & RIGHT) != 0) Modos.tecla(4);
      else if ((e & HIT) != 0) Modos.tecla(5);
      old = keys; hold = true; return;
    }
    if (hold) { if (keys != 0) { old = keys; return; } hold = false; }
    int k = keys, dx = ((k & RIGHT) != 0 ? 1 : 0) - ((k & LEFT) != 0 ? 1 : 0), dy = ((k & DOWN) != 0 ? 1 : 0) - ((k & UP) != 0 ? 1 : 0);
    int edge = k & ~old & (HIT | KI | B3 | B4);
    if (edge != 0) { pend |= edge; age = 6; } else if (age > 0 && --age == 0) pend = 0;
    Controller.GamePad p = tm.controller.gamePad;
    boolean fight = p.buttonCount > 1 && p.buttonObj[0].Type == 1;
    if (fight) {
      cursor = 0;
      touch(0, (k & 15) != 0, (old & 15) != 0, p.buttonObj[0].Pos[0] + 10 + dx * 45, p.buttonObj[0].Pos[1] + 10 + dy * 45);
      for (int i = 1; i < 7 && i < p.buttonCount; i++) {
        int b = HIT << i - 1;
        if (((k | old) & b) != 0) touch(i < 5 ? i : 4, (k & b) != 0, (old & b) != 0, p.buttonObj[i].Pos[0], p.buttonObj[i].Pos[1]);
      }
    } else {
      if ((k & 15) != 0) { cursor = Math.min(cursor + 1, 40); int v = 2 + cursor / 5; cx = Math.max(0, Math.min(479, cx + dx * v)); cy = Math.max(0, Math.min(319, cy + dy * v)); }
      else if (cursor > 1) cursor = 1;
      if (((k | old) & HIT) != 0) { touch(0, (k & HIT) != 0, (old & HIT) != 0, cx, cy); cursor = Math.max(cursor, 1); }
    }
    old = k;
  }
  private int map(int c) {
    switch (c) {
      case KEY_NUM2: return UP; case KEY_NUM8: return DOWN; case KEY_NUM4: return LEFT; case KEY_NUM6: return RIGHT;
      case KEY_NUM5: return HIT; case KEY_NUM7: return KI; case KEY_NUM9: return B3; case KEY_STAR: return B4; case KEY_POUND: return B5; case KEY_NUM0: return FACE;
      case KEY_NUM1: return UP | LEFT; case KEY_NUM3: return UP | RIGHT;
    }
    int a = getGameAction(c);
    if (a == FIRE) return HIT;
    if (a != UP_A && a != DOWN_A && a != LEFT_A && a != RIGHT_A) return 0;
    if (rot) return a == UP_A ? LEFT : a == DOWN_A ? RIGHT : a == LEFT_A ? DOWN : UP;
    return a == UP_A ? UP : a == DOWN_A ? DOWN : a == LEFT_A ? LEFT : RIGHT;
  }
  private static final int UP_A = Canvas.UP, DOWN_A = Canvas.DOWN, LEFT_A = Canvas.LEFT, RIGHT_A = Canvas.RIGHT;
  protected void keyPressed(int c) { if (c == -7 || c == -6 || c == -11) { if (Modos.tela != 0) Modos.voltar(); else gw.bBackKey = true; } else keys |= map(c); }
  protected void keyReleased(int c) { keys &= ~map(c); }
  private void finger(int x, int y, int begin) {
    x -= vx; y -= vy;
    int a = rot ? y : x, b = rot ? vw - x : y;
    cursor = 0;
    int gx = a * gw.iScreenScalWidth / Math.max(1, gw.iScreenBaseWidth) - gw.iScreenOffsetX, gy = b * 320 / Math.max(1, gw.iScreenBaseHeight);
    if (Modos.tela != 0) { if (begin == 1) Modos.toque(gx, gy); return; }
    gw.keyData.Set(gx, gy, begin, 0);
  }
  protected void pointerPressed(int x, int y) { finger(x, y, 1); }
  protected void pointerDragged(int x, int y) { finger(x, y, 0); }
  protected void pointerReleased(int x, int y) { gw.keyData.Clear(0); }
}
