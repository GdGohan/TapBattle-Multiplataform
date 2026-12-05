import java.util.Random;
import javax.microedition.rms.RecordStore;

/** Torneio e Mission 100, os modos da versao GdGohan (java/ExtraModes.java), com as telas desenhadas em M3G.
 *  O motor pergunta com esperar(): 0 segue, 1 espera (a tela fica aberta e o motor para), 2 o jogador saiu. */
final class Modos {
  static final int NADA = 0, TORNEIO = 1, MISSAO = 2;
  static final int MENU = 1, CARTAO = 2;
  private static final int[] CHAVE = {4, 8, 16};                  // lutadores na chave: facil, normal, dificil
  private static final int LUTAS = 100;
  private static final String[] NOME = {"Goku", "Kuririn", "Gohan", "Piccolo", "Vegeta", "Freeza", "Cell", "Trunks", "Majin Boo", "Goku SSJ3", "Gotenks", "Bardock", "Vegetto"};
  private static final boolean PT;
  static { String l = System.getProperty("microedition.locale"); PT = l == null || l.startsWith("pt"); }
  private static final Random rnd = new Random();

  static int modo, lutas;
  private static boolean comecou;
  private static int dif, rodadas, tam, vaga;
  private static int[] rivais = new int[0], vagas;
  private static int[][] vence;                                     // vence[r][i]: quem chega a rodada r na posicao i

  static int tela;                                                  // 0: fechada
  private static int etapa, sel, resposta = -1;

  private static String tr(String pt, String en) { return PT ? pt : en; }
  private static String nome(int c) { return c >= 0 && c < NOME.length ? NOME[c] : "???"; }

  static void reset() { modo = NADA; lutas = 0; comecou = false; rivais = new int[0]; vagas = null; vence = null; tela = 0; resposta = -1; st.Dispose(null); }

  static int esperar(int t, int luta) {
    if (resposta >= 0) { int r = resposta; resposta = -1; return r; }
    if (tela == 0) { tela = t; etapa = luta; sel = 0; mudou = true; }
    return 1;
  }
  private static void fechar(int r) { resposta = r; tela = 0; st.Dispose(null); }

  // --- regras, iguais as de ExtraModes ---
  static boolean comecou() { return comecou; }
  static void comecar(int jogador, int d, int[] livres) {
    comecou = true;
    dif = Math.max(0, Math.min(2, d));
    if (livres.length == 0) livres = new int[] {jogador};
    if (modo == TORNEIO) {
      rodadas = 1;
      while (1 << rodadas < CHAVE[dif] && rodadas < 5) rodadas++;
      tam = 1 << rodadas;
      int[] pool = new int[livres.length]; int n = 0;
      for (int i = 0; i < livres.length; i++) if (livres[i] != jogador) pool[n++] = livres[i];
      if (n == 0) pool[n++] = jogador;
      for (int i = n - 1; i > 0; i--) { int j = rnd.nextInt(i + 1), x = pool[i]; pool[i] = pool[j]; pool[j] = x; }
      vagas = new int[tam];
      vaga = rnd.nextInt(tam);
      for (int i = 0, p = 0; i < tam; i++) vagas[i] = i == vaga ? jogador : pool[p++ % n];
      vence = new int[rodadas + 1][];
      vence[0] = vagas;
      for (int r = 1; r <= rodadas; r++) {
        vence[r] = new int[tam >> r];
        for (int b = 0; b < vence[r].length; b++)
          vence[r][b] = vaga >> r == b ? jogador : vence[r - 1][2 * b + (rnd.nextInt(2))];
      }
      lutas = rodadas;
      rivais = new int[rodadas];
      for (int r = 0; r < rodadas; r++) rivais[r] = vence[r][vaga >> r ^ 1];
    } else {
      lutas = LUTAS;
      rivais = new int[lutas];
      for (int i = 0, ant = -1; i < lutas; i++) {
        int c = livres[rnd.nextInt(livres.length)];
        for (int g = 0; c == ant && livres.length > 1 && g < 20; g++) c = livres[rnd.nextInt(livres.length)];
        rivais[i] = ant = c;
      }
    }
  }
  static int rival(int luta) { return rivais.length == 0 ? -1 : rivais[Math.max(0, Math.min(luta, rivais.length - 1))]; }
  static int nivelCpu(int luta) {
    int[] lo = {1, 2, 4}, hi = {3, 5, 7};
    int span = Math.max(1, lutas - 1);
    return lo[dif] + (hi[dif] - lo[dif]) * Math.min(luta, span) / span;
  }
  static int nivelCarta(int luta, int base) { return modo == MISSAO ? base + luta / 10 : base; }
  static void inicioLuta(int luta) { if (modo == MISSAO && luta + 1 > recorde()) gravar(luta + 1); }
  static void fim() { if (modo == MISSAO) gravar(lutas); }

  private static int recorde = -1;
  static int recorde() {
    if (recorde < 0) {
      recorde = 0;
      try { RecordStore r = RecordStore.openRecordStore("tcbm100", true); if (r.getNumRecords() > 0) { byte[] b = r.getRecord(1); recorde = (b[0] & 255) << 8 | b[1] & 255; } r.closeRecordStore(); } catch (Exception e) { }
    }
    return recorde;
  }
  private static void gravar(int n) {
    if (n <= recorde()) return;
    recorde = n;
    try {
      RecordStore r = RecordStore.openRecordStore("tcbm100", true); byte[] b = {(byte) (n >> 8), (byte) n};
      if (r.getNumRecords() == 0) r.addRecord(b, 0, 2); else r.setRecord(1, b, 0, 2);
      r.closeRecordStore();
    } catch (Exception e) { }
  }

  // --- opcao: esconder o desenho do direcional e dos botoes na luta (os toques e as teclas continuam) ---
  private static int pad = -1;
  static boolean semPad() {
    if (pad < 0) {
      pad = 0;
      try { RecordStore r = RecordStore.openRecordStore("tcbpad", true); if (r.getNumRecords() > 0) pad = r.getRecord(1)[0] & 1; r.closeRecordStore(); } catch (Exception e) { }
    }
    return pad == 1;
  }
  private static void trocarPad() {
    pad = semPad() ? 0 : 1;
    try {
      RecordStore r = RecordStore.openRecordStore("tcbpad", true); byte[] b = {(byte) pad};
      if (r.getNumRecords() == 0) r.addRecord(b, 0, 1); else r.setRecord(1, b, 0, 1);
      r.closeRecordStore();
    } catch (Exception e) { }
  }

  // --- teclas e toque ---
  private static int itens() { return tela == MENU ? 5 : 2; }
  /** 1 cima, 2 baixo, 3 esquerda, 4 direita, 5 confirma. */
  static void tecla(int k) {
    int n = itens();
    if (k == 1 || k == 3) { sel = (sel + n - 1) % n; mudou = true; }
    else if (k == 2 || k == 4) { sel = (sel + 1) % n; mudou = true; }
    else if (k == 5) escolher(sel);
  }
  static void voltar() { fechar(2); }
  private static void escolher(int i) {
    if (tela == MENU) {
      if (i == 3) { trocarPad(); mudou = true; return; }
      if (i == 4) { fechar(2); return; }
      modo = i == 1 ? TORNEIO : i == 2 ? MISSAO : NADA;
      fechar(0);
    } else fechar(i == 0 ? 0 : 2);
  }
  /** Toque em coordenadas do jogo (480x320). */
  static void toque(int x, int y) {
    for (int i = 0; i < itens(); i++)
      if (x >= bx(i) && x < bx(i) + bw() && y >= by(i) && y < by(i) + bh()) { sel = i; escolher(i); return; }
  }
  private static int bx(int i) { return tela == MENU ? 140 : i == 0 ? 256 : 94; }
  private static int by(int i) { return tela == MENU ? 54 + i * 43 : 270; }
  private static int bw() { return tela == MENU ? 200 : 130; }
  private static int bh() { return tela == MENU ? 36 : 36; }

  // --- desenho ---
  private static final StringTexture st = new StringTexture();
  private static final String[] txt = new String[32];
  private static final RectF[] pos = new RectF[32];
  private static int ntxt;
  private static boolean mudou;
  private static int ox, oy;

  private static void caixa(int x, int y, int w, int h, int c) {
    Graphics2D g = Graphics2D.getInstance();
    g.setColor(null, c >> 16 & 255, c >> 8 & 255, c & 255, c >>> 24);
    g.drawFillRect(null, x + ox, y + oy, w, h);
  }
  /** Texto centrado em (x, y + h/2), reduzido para caber em w por h. */
  private static void texto(String s, int x, int y, int w, int h, int cor) {
    int i = 0;
    while (i < ntxt && !txt[i].equals(s)) i++;
    if (i == ntxt) {
      if (ntxt == txt.length) return;
      txt[i] = s; pos[i] = st.drawString(s, h >= 24 ? 20 : 16, cor >> 16 & 255, cor >> 8 & 255, cor & 255, 255); ntxt++;
    }
    RectF r = pos[i];
    float tw = r.right, th = r.bottom - r.top, k = Math.min(1f, Math.min(w / tw, h / th));
    int dw = (int) (tw * k), dh = (int) (th * k);
    Graphics2D g = Graphics2D.getInstance();
    g.setColorGl(null, 255, 255, 255, 255);
    g.drawTexture(null, st.GetImage(), x - dw / 2 + ox, y + (h - dh) / 2 + oy, dw, dh, 0, r.top / st.GetHeight(), tw / st.GetWidth(), th / st.GetHeight());
  }

  static void desenhar(GlobalWork gw) {
    Graphics2D g = Graphics2D.getInstance();
    if (mudou) { st.clear(); ntxt = 0; mudou = false; }
    g.clear(null); g.clearMatrix(null); g.drawMode(null, 0);
    ox = gw.iScreenDrawOffsetX; oy = gw.iScreenDrawOffsetY;
    caixa(-gw.iScreenOffsetX, 0, gw.iScreenScalWidth, 320, 0xff101828);
    caixa(-gw.iScreenOffsetX, 0, gw.iScreenScalWidth, 44, 0xff283860);
    if (tela == MENU) {
      texto(tr("Modos de jogo", "Game modes"), 240, 6, 400, 32, 0xffd34d);
      String[] it = {"Arcade", tr("Torneio", "Tournament"), "Mission 100", tr("Botoes na tela: ", "On-screen pad: ") + (semPad() ? tr("nao", "off") : tr("sim", "on")), tr("Voltar", "Back")};
      for (int i = 0; i < 5; i++) { caixa(bx(i), by(i), bw(), bh(), i == sel ? 0xffe07000 : 0xff304060); texto(it[i], 240, by(i) + 6, bw() - 12, bh() - 12, 0xffffff); }
      int r = recorde();
      if (r > 0) texto(tr("Recorde no Mission 100: luta ", "Mission 100 best: fight ") + r, 240, 276, 440, 20, 0xc0c8e0);
    } else {
      String t = modo == TORNEIO ? (etapa == lutas - 1 ? tr("Torneio - Final", "Tournament - Final") : tr("Torneio - Rodada ", "Tournament - Round ") + (etapa + 1) + "/" + lutas)
          : "Mission 100 - " + tr("Luta ", "Fight ") + (etapa + 1) + "/" + lutas;
      texto(t, 240, 6, 440, 32, 0xffd34d);
      if (modo == TORNEIO) chave(); else {
        texto(tr("Rival: ", "Opponent: ") + nome(rival(etapa)), 240, 80, 440, 28, 0xffffff);
        texto(tr("Recorde: luta ", "Best: fight ") + recorde(), 240, 136, 440, 20, 0xc0c8e0);
        texto(tr("Venca ", "Win ") + lutas + tr(" lutas seguidas.", " fights in a row."), 240, 176, 440, 20, 0xc0c8e0);
      }
      String[] b = {tr("Lutar!", "Fight!"), tr("Sair", "Quit")};
      for (int i = 0; i < 2; i++) { caixa(bx(i), by(i), bw(), bh(), i == sel ? 0xffe07000 : 0xff304060); texto(b[i], bx(i) + bw() / 2, by(i) + 6, bw() - 12, bh() - 12, 0xffffff); }
    }
    g.flash(null);
  }

  /** A chave do torneio: uma coluna por rodada; quem ainda nao lutou aparece como ???. */
  private static void chave() {
    int cols = rodadas + 1, cw = 470 / cols;
    for (int c = 0; c < cols; c++) {
      int n = tam >> c, sp = 216 / n, h = Math.min(24, sp - 2);
      for (int i = 0; i < n; i++) {
        boolean eu = c <= etapa && vaga >> c == i, rival = c == etapa && (vaga >> c ^ 1) == i, sabe = c <= etapa;
        int x = 5 + c * cw, y = 48 + sp * i + (sp - h) / 2;
        caixa(x, y, cw - 8, h, eu ? 0xffe07000 : rival ? 0xffb02020 : 0xff304060);
        texto(sabe ? nome(vence[c][i]) : "???", x + (cw - 8) / 2, y + 1, cw - 12, h - 2, 0xffffff);
        if (c > 0) caixa(x - 8, y + h / 2, 8, 1, 0xff8090b0);
      }
    }
  }
}
