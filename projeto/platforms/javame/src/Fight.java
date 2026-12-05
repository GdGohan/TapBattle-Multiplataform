/**
 * Regras da luta: so inteiros e vetores fixos, sem criar objetos nem desenhar nada. Serve de base tambem para o GBA.
 * Um step() = 1/60 s, como no jogo original. Posicoes e velocidades em 1/256 de pixel do jogo; o chao e y = 0 e subir e negativo.
 * Os quadros dos golpes (tempo, movimento, area de acerto) vem do .dac de cada personagem, gerados por recursos.py.
 */
final class Fight {
  static final int LEFT = 1, RIGHT = 2, UP = 4, DOWN = 8, ATK = 16, KI = 32, ULT = 64, CHARGE = 128;
  /* golpes: mesma ordem de GOLPES em recursos.py */
  static final int IDLE = 0, FLY = 1, AIR = 2, GUARD = 3, HURT = 4, BLOWN = 5, LYING = 6, GETUP = 7, WIN = 8, CHARGING = 9,
      HIT1 = 10, HIT4 = 13, SMASH = 14, SHOT = 15, FINAL = 16, DASH = 17;
  /* campos de cada quadro */
  static final int F_POSE = 0, F_TIME = 1, F_VX = 2, F_VY = 3, F_AX = 4, F_FLAG = 6, F_HX = 7, F_HY = 8, F_HW = 9, F_HH = 10, F_SX = 11, F_SY = 12, F_SIZE = 13;
  static final int HP = 1000, KIMAX = 1000, WORLD = 900, HALF = 28, FAR = 290;
  static final int S_HIT = 1, S_STRONG = 2, S_BOOM = 4, S_BEAM = 8, S_KI = 16, S_DASH = 32;
  private static final int[] DMG = {26, 28, 32, 38, 70, 45, 42};          /* HIT1..HIT4, SMASH, energia, cada acerto do golpe final */

  static final short[][] table = new short[2][], body = new short[2][];
  static final int[] atk = new int[2];
  static final int[] x = new int[2], y = new int[2], vx = new int[2], vy = new int[2], ax = new int[2], dir = new int[2];
  static final int[] mv = new int[2], fr = new int[2], t = new int[2], hp = new int[2], ki = new int[2], combo = new int[2], comboT = new int[2];
  private static final int[] prev = new int[2], stun = new int[2], want = new int[2];
  private static final boolean[] done = new boolean[2];
  /* energia de cada um: bt = 0 nenhuma, 1 bola, 2 raio do golpe final (de bx ate bh) */
  static final int[] bt = new int[2], bx = new int[2], by = new int[2], bh = new int[2], bl = new int[2], bd = new int[2];
  static int clash, clashT;                                               /* choque dos dois raios: positivo = jogador 1 na frente */
  static int fxX, fxY, fxT, fxKind, shake, stop, sound, clock, over;      /* over: 0 lutando, 1 ou 2 = quem venceu, 3 = empate */
  static boolean training;
  private static int seed = 12345;
  private static final int[] aiT = new int[2], aiK = new int[2];

  static int rnd(int n) { seed = seed * 1103515245 + 12345; return ((seed >>> 16) & 32767) % n; }

  static void reset(boolean keepKi) {
    for (int p = 0; p < 2; p++) {
      x[p] = (WORLD / 2 + (p == 0 ? -90 : 90)) << 8; y[p] = vx[p] = vy[p] = ax[p] = 0; dir[p] = p == 0 ? 1 : -1;
      hp[p] = HP; if (!keepKi) ki[p] = 300;
      combo[p] = comboT[p] = prev[p] = stun[p] = bt[p] = aiT[p] = aiK[p] = 0; set(p, IDLE);
    }
    clash = clashT = fxT = shake = stop = sound = over = 0; clock = 99 * 60;
  }

  static int frame(int p, int field) { return body[p][table[p][mv[p]] + 1 + fr[p] * F_SIZE + field]; }
  static int pose(int p) { return frame(p, F_POSE); }
  static void set(int p, int m) { mv[p] = m; fr[p] = 0; done[p] = false; want[p] = 0; enter(p); }

  private static void enter(int p) {
    int m = mv[p];
    t[p] = frame(p, F_TIME);
    if (m <= LYING) return;                                               /* nestes o movimento e da luta, nao do quadro */
    int f = frame(p, F_FLAG);
    if ((f & 1) == 0) { vx[p] = 0; vy[p] = 0; }
    if (frame(p, F_VX) != 0) vx[p] = frame(p, F_VX) * dir[p];
    if (frame(p, F_VY) != 0 && y[p] < 0) vy[p] = frame(p, F_VY);
    ax[p] = frame(p, F_AX) * dir[p];
    if ((f & 4) != 0 && !done[p]) {
      if (m == SHOT) { done[p] = true; fire(p, 1); sound |= S_KI; }
      if (m == FINAL) { done[p] = true; fire(p, 2); sound |= S_BEAM; }
    }
  }

  private static void fire(int p, int type) {
    bt[p] = type; bd[p] = dir[p]; bx[p] = bh[p] = x[p] + (Math.max(type == 1 ? 40 : 85, frame(p, F_SX)) * dir[p] << 8);
    by[p] = y[p] + (Math.max(-95, Math.min(-50, frame(p, F_SY))) << 8); bl[p] = type == 1 ? 90 : 100;
  }

  private static boolean free(int m) { return m < HURT || m == CHARGING; }
  private static boolean safe(int m) { return m == BLOWN || m == LYING || m == GETUP || m == WIN; }

  private static void control(int p, int in) {
    int o = 1 - p, press = in & ~prev[p], m = mv[p];
    prev[p] = in;
    if ((press & ATK) != 0 && (m >= HIT1 && m <= HIT4 || m == DASH)) want[p] = 1;                        /* continua a sequencia */
    if (!free(m)) return;
    dir[p] = x[o] >= x[p] ? 1 : -1;
    if ((press & ULT) != 0 && ki[p] >= KIMAX && bt[p] == 0) { ki[p] = 0; vx[p] = vy[p] = 0; set(p, FINAL); return; }
    if ((press & KI) != 0 && ki[p] >= 80 && bt[p] == 0) { ki[p] -= 80; vx[p] = vy[p] = 0; set(p, SHOT); return; }
    if ((press & ATK) != 0) {
      if (Math.abs(x[o] - x[p]) > 95 << 8) { set(p, DASH); want[p] = 1; sound |= S_DASH; }
      else set(p, (in & DOWN) != 0 ? SMASH : (in & UP) != 0 ? HIT4 : HIT1);
      return;
    }
    int s = (in & RIGHT) != 0 ? 900 : (in & LEFT) != 0 ? -900 : 0;
    if (m == AIR) { vx[p] = s * 3 / 4; return; }
    if ((in & CHARGE) != 0) { vx[p] = ax[p] = 0; if (m != CHARGING) set(p, CHARGING); ki[p] = Math.min(KIMAX, ki[p] + 5); return; }
    if ((in & UP) != 0) { set(p, AIR); vy[p] = -2300; return; }
    int next = (in & DOWN) != 0 ? GUARD : s != 0 ? FLY : IDLE;
    if (m != next) set(p, next);
    vx[p] = next == FLY ? s : 0; ax[p] = 0;
  }

  private static void animate(int p) {
    int m = mv[p];
    x[p] += vx[p]; y[p] += vy[p];
    if (ax[p] != 0) { int a = vx[p] + ax[p]; vx[p] = vx[p] > 0 != a > 0 ? 0 : a; }                        /* freia sem voltar para tras */
    if (y[p] < 0 && m != FINAL && m != SHOT && (m < HIT1 || m == DASH)) vy[p] += 105;
    if (y[p] >= 0) {
      boolean fall = vy[p] > 0;
      y[p] = 0; if (fall) vy[p] = 0;
      if (m == AIR && fall) { set(p, IDLE); vx[p] = 0; return; }
      if (m == BLOWN && fall) { set(p, LYING); vx[p] = 0; stun[p] = 34; shake = 8; return; }
    }
    if (x[p] < HALF << 8) wall(p, HALF << 8);
    if (x[p] > WORLD - HALF << 8) wall(p, WORLD - HALF << 8);
    if (m == HURT) { vx[p] = vx[p] * 15 / 16; if (--stun[p] <= 0) back(p); return; }
    if (m == LYING) { if (--stun[p] <= 0 && hp[p] > 0) set(p, GETUP); return; }
    if (m == DASH && want[p] != 0 && Math.abs(x[1 - p] - x[p]) < 80 << 8) { vx[p] = ax[p] = 0; set(p, HIT1); return; }
    if (m == FINAL && bt[p] == 2) { vx[p] = vy[p] = ax[p] = 0; return; }                                  /* segura a pose enquanto o raio dura */
    if (m >= HIT1 && m <= HIT4 && want[p] != 0 && done[p] && t[p] <= 2) { set(p, m + 1); return; }
    if (--t[p] > 0) return;
    if (++fr[p] >= body[p][table[p][m]]) {
      fr[p] = 0;
      if (m >= HIT1 || m == GETUP) { back(p); return; }
      if (m == WIN) fr[p] = body[p][table[p][m]] - 1;
    }
    enter(p);
  }

  private static void back(int p) { vx[p] = ax[p] = 0; set(p, y[p] < 0 ? AIR : IDLE); }

  private static void wall(int p, int to) {
    x[p] = to;
    if (mv[p] == BLOWN && Math.abs(vx[p]) > 1200) { vx[p] = -vx[p] / 3; shake = 10; sound |= S_BOOM; hurt(p, 20); }
  }

  private static void hurt(int p, int d) {
    hp[p] -= d;
    if (training && hp[p] < HP / 4) hp[p] = HP;
    if (hp[p] < 0) hp[p] = 0;
  }

  /** d levou um golpe de a. strong: cai no chao. side: para que lado vai. */
  private static void damage(int a, int d, int dmg, boolean strong, int side) {
    dmg = dmg * atk[a] / 100;
    fxX = (x[d] * 3 + x[a]) / 4; fxY = y[d] - (60 << 8); fxT = 10; fxKind = strong ? 1 : 0;
    if (mv[d] == GUARD && clashT == 0) { hurt(d, dmg / 6); ki[d] = Math.min(KIMAX, ki[d] + dmg / 2); x[d] += side * 900; sound |= S_HIT; return; }
    hurt(d, dmg); ki[a] = Math.min(KIMAX, ki[a] + dmg); ki[d] = Math.min(KIMAX, ki[d] + dmg / 2);
    combo[a] = comboT[a] > 0 ? combo[a] + 1 : 1; comboT[a] = 50;
    if (bt[d] == 2) bt[d] = 0;
    dir[d] = -side; ax[d] = 0;
    if (strong || hp[d] == 0) { set(d, BLOWN); vx[d] = side * 2200; vy[d] = -1300; shake = 8; sound |= S_STRONG; }
    else { set(d, HURT); stun[d] = 24; vx[d] = side * 420; vy[d] = y[d] < 0 ? -200 : 0; sound |= S_HIT; }
    stop = strong ? 8 : 4;
  }

  private static void melee(int a) {
    int d = 1 - a;
    if (done[a] || mv[a] < HIT1 || mv[a] > SMASH || safe(mv[d]) || (frame(a, F_FLAG) & 2) == 0) return;
    int w = frame(a, F_HW), l = dir[a] > 0 ? frame(a, F_HX) : -frame(a, F_HX) - w, dx = x[d] - x[a] >> 8, dy = y[d] - y[a] >> 8;
    if (dx - 32 > l + w || dx + 32 < l || dy - 112 > frame(a, F_HY) + frame(a, F_HH) || dy < frame(a, F_HY)) return;
    done[a] = true;
    damage(a, d, DMG[mv[a] - HIT1], mv[a] == SMASH, dir[a]);
  }

  private static void energy(int p) {
    int d = 1 - p, over2 = (y[d] - by[p]) >> 8;                           /* pes do alvo, a partir da altura da energia */
    if (bt[p] == 0 || clashT > 0) return;
    if (--bl[p] <= 0) { bt[p] = 0; return; }
    if (bt[p] == 1) {
      bx[p] += bd[p] * 2300;
      if (bt[d] == 1 && Math.abs(bx[p] - bx[d]) < 30 << 8 && Math.abs(by[p] - by[d]) < 40 << 8) { bt[p] = bt[d] = 0; fxX = bx[p]; fxY = by[p]; fxT = 14; fxKind = 1; sound |= S_BOOM; return; }
      if (Math.abs(bx[p] - x[d]) < 40 << 8 && over2 > -16 && over2 < 120 && !safe(mv[d])) { bt[p] = 0; damage(p, d, DMG[5], false, bd[p]); fxKind = 1; }
      return;
    }
    bh[p] = Math.max(0, Math.min(WORLD << 8, bh[p] + bd[p] * 3400));
    int dx = (x[d] - bx[p]) * bd[p];
    if (dx > 0 && dx < (bh[p] - bx[p]) * bd[p] + (30 << 8) && over2 > -30 && over2 < 140 && bl[p] % 12 == 0 && !safe(mv[d])) {
      damage(p, d, DMG[6], bl[p] <= 12, bd[p]); if (mv[d] == HURT) vx[d] = 0; stop = 0; fxKind = 1; shake = 6; sound |= S_BOOM;
    }
  }

  /** Os dois raios se encontram: quem apertar ataque mais vezes empurra o outro. */
  private static void struggle(int in0, int in1) {
    if (bt[0] != 2 || bt[1] != 2 || bd[0] == bd[1] || Math.abs(by[0] - by[1]) >= 70 << 8) { clashT = 0; return; }
    if (clashT == 0) { clashT = 180; clash = 0; }
    if ((in0 & ~prev[0] & (ATK | KI)) != 0) clash += 12;
    if ((in1 & ~prev[1] & (ATK | KI)) != 0) clash -= 12;
    shake = 3;
    bh[0] = bh[1] = (bx[0] + bx[1]) / 2 + (bx[1] - bx[0]) / 200 * clash;
    if (--clashT <= 1 || clash >= 100 || clash <= -100) { int l = clash >= 0 ? 1 : 0; back(l); bt[l] = 0; bl[1 - l] = 60; clashT = 0; }
  }

  static void step(int in0, int in1) {
    if (shake > 0) shake--;
    if (fxT > 0) fxT--;
    if (stop > 0) { stop--; return; }
    if (over != 0) in0 = in1 = 0;
    struggle(in0, in1);
    control(0, in0); control(1, in1);
    animate(0); animate(1);
    if (!safe(mv[0]) && !safe(mv[1]) && Math.abs(y[0] - y[1]) < 90 << 8) {                                /* um nao atravessa o outro */
      int dx = x[1] - x[0], gap = (46 << 8) - Math.abs(dx);
      if (gap > 0) {
        int s = dx >= 0 ? gap / 2 : -gap / 2; x[0] -= s; x[1] += s;
        for (int p = 0; p < 2; p++) x[p] = Math.max(HALF << 8, Math.min(WORLD - HALF << 8, x[p]));
      }
    }
    int gap2 = Math.abs(x[1] - x[0]) - (FAR << 8);
    if (gap2 > 0) {                                                       /* os dois sempre cabem na tela: para quem esta se afastando mais */
      int l = x[0] < x[1] ? 0 : 1;
      if (vx[1 - l] >= -vx[l]) x[1 - l] -= gap2; else x[l] += gap2;
    }
    for (int p = 0; p < 2; p++) if (comboT[p] > 0 && --comboT[p] == 0) combo[p] = 0;
    if (over != 0) {
      for (int p = 0; p < 2; p++) { bt[p] = 0; if (over == p + 1 && free(mv[p]) && mv[p] != AIR) { vx[p] = 0; set(p, WIN); } }
      return;
    }
    int a = rnd(2); melee(a); melee(1 - a); energy(a); energy(1 - a);
    if (!training && --clock <= 0) over = hp[0] == hp[1] ? 3 : hp[0] > hp[1] ? 1 : 2;
    if (hp[0] == 0 || hp[1] == 0) { over = hp[0] == hp[1] ? 3 : hp[1] == 0 ? 1 : 2; sound |= S_BOOM; stop = 30; }
  }

  /** Botoes da CPU. level de 0 a 12. */
  static int cpu(int p, int level) {
    int o = 1 - p, d = Math.abs(x[o] - x[p]) >> 8, fw = x[o] > x[p] ? RIGHT : LEFT, bw = fw == RIGHT ? LEFT : RIGHT;
    if (clashT > 0) return rnd(22 - level) == 0 ? ATK : 0;
    if (mv[p] >= HIT1 && mv[p] <= HIT4) return done[p] && rnd(14 - level) == 0 ? ATK : 0;
    if (--aiT[p] > 0) { int k = aiK[p]; aiK[p] &= ~(ATK | KI | ULT | UP); return k; }
    aiT[p] = 8 + rnd(44 - level * 3);
    int r = rnd(100), k;
    boolean threat = mv[o] >= HIT1 && mv[o] <= SMASH && d < 110 || bt[o] != 0;
    if (safe(mv[o])) k = r < 60 ? CHARGE : r < 80 ? bw : 0;
    else if (threat && r < 15 + level * 5) k = DOWN;
    else if (ki[p] >= KIMAX && d > 80 && r < 30 + level * 4) k = ULT;
    else if (d < 100) k = r < 45 + level * 3 ? ATK : r < 85 ? bw : UP;
    else k = r < 30 ? ATK : r < 50 ? KI : r < 70 ? fw : r < 88 ? CHARGE : UP | fw;
    return aiK[p] = k;
  }
}
