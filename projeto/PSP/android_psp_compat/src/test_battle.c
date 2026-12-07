/* test_battle.c - driver de teste (PC): TCB_AUTOBATTLE=<char> pula do menu para uma luta, encosta os lutadores na borda direita
 * do stage, aperta um botao (TCB_BTN=z|x|a|s) e registra os estados dos lutadores e dos objetos dos slots 1/2 (fundo e bobj).
 *   TCB_AUTOBATTLE=0  TCB_BTN=a  TCB_EDGE=1(padrao)  TCB_BTN_START=<frames apos o inicio da luta>
 * Sem TCB_AUTOBATTLE nao faz nada. */
#ifndef __PSP__
#include <stdlib.h>
#ifdef _WIN32                                                       /* sem windows.h (conflita com nomes do jogo) */
typedef struct { unsigned long cb, faults; size_t pws, ws, qppp, qpp, qpnp, qnp, pf, ppf, priv; } TcbPMC;
__declspec(dllimport) int __stdcall K32GetProcessMemoryInfo(void *, TcbPMC *, unsigned long);
__declspec(dllimport) void *__stdcall GetCurrentProcess(void);
#endif
#include <stdio.h>
#include <string.h>
#include "android_psp.h"
#include "j2c_all.h"
#include "game_boot.h"
#include "gles_soft.h"
extern void *TCB_manager(void);
/* definido em sdl_main.c (captura de tela); fraco aqui para plataformas sem ele (3DS/Vita/...) */
__attribute__((weak)) void tcb_shot_now(void) {}

static int g_t0 = -1, g_fight = -1, g_jumped, g_jframe;
static unsigned g_pad;
static unsigned long g_lastHash;

static unsigned btn_bit(char c) {
  switch (c) { case 'z': return AP_PAD_CROSS; case 'x': return AP_PAD_CIRCLE; case 'a': return AP_PAD_SQUARE; case 's': return AP_PAD_TRIANGLE;
    case '4': return AP_PAD_LEFT; case '6': return AP_PAD_RIGHT; case '8': return AP_PAD_UP; case '2': return AP_PAD_DOWN; case 'r': return AP_PAD_R; case 'l': return AP_PAD_L; default: return 0; }
}
unsigned tcb_test_pad(void) { return g_pad; }

static void log_state(int frame) {
  TCBManajer *t = (TCBManajer *)TCB_manager(); if (!t) return;
  char b[2400]; int k = 0; unsigned long h = 1469598103u;
  for (int p = 0; p < 2; p++) {
    TCB *tp = TCBManajer_tcbPlayer ? TCBManajer_tcbPlayer[p] : NULL; if (!tp || !tp->obj) continue;
    k += snprintf(b + k, sizeof b - k, "P%d[md=%d ano=%d sx=%d] ", p, (int)tp->md, (int)tp->obj->ano, (int)((TCBManajer_PlayerXPos[p] - TCBManajer_iBackXPos) >> 16));
  }
  int n1 = 0, n2 = 0;
  for (ObjReq *o = t->pObjReqBuffer; o; o = o->next) {
    int at = o->acttype & ~1044480;
    if (at != 1 && at != 2) continue;
    if (getenv("TCB_WALL")) continue;
    if (at == 1) n1++; else n2++;
    k += snprintf(b + k, sizeof b - k, "{s%d ano=%d img=%d apt=%d pat=%d fl=%x a=%d x=%d y=%d} ", at, (int)o->ano, (int)o->img, (int)o->apt, (int)o->pat, (unsigned)o->wActFlag, (int)o->iAlpha, (int)(o->x >> 16), (int)(o->y >> 16));
  }
  if (getenv("TCB_WALL")) {   /* parede: frame do golpe (opt) e reacao do atingido (tipo de dano, coluna 12 da tabela) */
    GameData *g = t->pGameData;
    k += snprintf(b + k, sizeof b - k, "W[base=%d lim=%d..%d bxo=%d fw=%d walls=%d/%d armed=%d] ", (int)(TCBManajer_iBaseXPos >> 16), (int)(StageLimit_baseMin >> 16), (int)(StageLimit_baseMax >> 16), (int)(TCBManajer_iBackXOffset >> 16), (int)TCBManajer_bForceWall, StageLimit_all ? J2CList_size(StageLimit_all) : -1, StageLimit_active ? J2CList_size(StageLimit_active) : -1, (int)StageLimit_armed);
    if (StageLimit_active && J2CList_size(StageLimit_active) > 0) { Wall *w0 = (Wall *)J2CList_get(StageLimit_active, 0); k += snprintf(b + k, sizeof b - k, "w0{side=%d hp=%d dmg=%d max=%d lim=%d br=%d} ", w0->side, w0->hp, w0->dmg, w0->max, w0->limit, w0->breaks); }
    for (int p = 0; p < 2; p++) {
      TCB *tp = TCBManajer_tcbPlayer[p]; if (!tp || !tp->obj) continue; ObjReq *o = tp->obj;
      int col12 = -99;
      if (g && tp->md == 876) { int ty = TCBManajer_DamageType[p] + 10; col12 = g->piGameData[g->piGameDataPos[ty] + TCBManajer_DamageIndex[p] * g->piGameDataXSize[ty] + 12]; }
      k += snprintf(b + k, sizeof b - k, "P%d{act=%x opt=%x d=%d,%d,%d,%d hit=%d dt=%d di=%d c12=%d wall=%d ys=%d st=%x} ", p, (unsigned)o->wActFlag, (unsigned)o->wOptFlag,
                    (int)o->OptData[0], (int)o->OptData[1], (int)o->OptData[2], (int)o->OptData[3], (int)o->iHitNum,
                    (int)TCBManajer_DamageType[p], (int)TCBManajer_DamageIndex[p], col12, (int)TCBManajer_DamageWall[p], (int)TCBManajer_DamageYSpeed[p], (unsigned)TCBManajer_PlayerState[p]);
    }
  }
  if (getenv("TCB_TASKS")) { k += snprintf(b + k, sizeof b - k, "T:"); for (TCB *tt = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; tt; tt = tt->next) k += snprintf(b + k, sizeof b - k, "%d,", (int)tt->md); }
  for (int i = 0; i < k; i++) h = (h ^ (unsigned char)b[i]) * 16777619u;
  if (h == g_lastHash) return;
  g_lastHash = h;
  fprintf(stderr, "[T f=%d bf=%d] n1=%d n2=%d %s\n", frame, frame - g_fight, n1, n2, b);
}

static void mem_report(const char *tag) {         /* TCB_MEM=1: memoria por parte (heap Java, texturas, processo) */
    extern size_t ap_tex_bytes(void), ap_tile_bytes(void), ap_bmp_bytes, ap_pcm_bytes; J2CMemStats m; J2C_mem_get_stats(&m);
    extern void ap_texcache_stats(size_t *, size_t *); extern size_t ap_texcache_loads; size_t cr = 0, cz = 0; ap_texcache_stats(&cr, &cz);
    extern const uint32_t *gles_soft_framebuffer(void); const uint32_t *fb = gles_soft_framebuffer(); uint32_t fh = 2166136261u;
    if (fb) for (int i = 0; i < 480 * 272; i++) fh = (fh ^ fb[i]) * 16777619u;
    fprintf(stderr, "[MEM] %s cache: residente=%luKB comprimido=%luKB recargas=%lu fb=%08x\n", tag, (unsigned long)(cr >> 10), (unsigned long)(cz >> 10), (unsigned long)ap_texcache_loads, fh);
    long priv = 0;
#ifdef _WIN32
    TcbPMC pc = { sizeof(TcbPMC) }; if (K32GetProcessMemoryInfo(GetCurrentProcess(), &pc, sizeof pc)) priv = (long)(pc.priv >> 10);
#endif
    fprintf(stderr, "[MEM] %s java=%luKB pico=%luKB blocos=%lu tex=%luKB tiles=%luKB bmp=%luKB pcm=%luKB processo=%ldKB\n", tag, (unsigned long)(m.current_bytes >> 10),
            (unsigned long)(m.peak_bytes >> 10), (unsigned long)m.live_blocks, (unsigned long)(ap_tex_bytes() >> 10), (unsigned long)(ap_tile_bytes() >> 10), (unsigned long)(ap_bmp_bytes >> 10), (unsigned long)(ap_pcm_bytes >> 10), priv);
  }
/* TCB_LAN=s|c: teste de LAN com duas instancias no PC. Do menu principal pula para a busca de rede (estado 766, versus), inicia
 * servidor ou cliente em 127.0.0.1 sem passar pelos dialogos e registra os estados ate a luta (ou o erro 792). */
static void lan_test(int frame, const char *mode) {
  static int jumped, started, last = -1, err = 0;
  extern WifiSearch *g_net_wifi;
  if (!jumped) {
    if (frame < 150) return;
    g_pad = (frame % 60) < 4 ? AP_PAD_CROSS : 0;
    for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md == 264) {
      TCBManajer_PlayerType[0] = 0; TCBManajer_PlayerType[1] = 1; TCBManajer_iPlayMode = 8; TCBManajer_iBluetoothMode = 0; TCBManajer_bBTSend = false;
      t->md = 765; t->lp = 0; jumped = 1; g_pad = 0; fprintf(stderr, "[LAN f=%d] salto para a busca de rede (%s)\n", frame, mode); break;
    }
    return;
  }
  if (!started && g_net_wifi) {
    if (getenv("TCB_LANPORT")) g_net_wifi->port = atoi(getenv("TCB_LANPORT"));
    started = 1;
    if (*mode == 's') WifiSearch_ServerStart(g_net_wifi, NULL, g_net_wifi->port);
    else { Thread_sleep(1500); WifiSearch_ClientStart(g_net_wifi, NULL, InetAddress_getByName("127.0.0.1"), g_net_wifi->port); }
    fprintf(stderr, "[LAN f=%d] %s iniciado na porta %d\n", frame, *mode == 's' ? "servidor" : "cliente", g_net_wifi->port);
  }
  GlobalWork *gw = Utility_GetGlobalWork();
  int md = -1;
  for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if ((t->prio & 0xff00) == 0x2000) { md = t->md; break; }
  g_pad = (gw && gw->iBluetoothOK == 1 && frame % 40 < 3) ? AP_PAD_CROSS : 0;
  { int k = frame % 40; float sc = GS_H / 320.f;                    /* montagem de cartas (1086): toque em confirmar */
    if (last == 1086) { g_pad = 0; if (k == 10) TCB_touch(0, 445.f * sc + (GS_W - 480.f * sc) * .5f, 300.f * sc); else if (k == 12) TCB_touch(1, 445.f * sc + (GS_W - 480.f * sc) * .5f, 300.f * sc); } }
  if (TCBManajer_bGameStart) {                                      /* luta: os dois lados tem de mostrar os mesmos numeros no mesmo tempo */
    static int bf; bf++; g_pad = (bf / 60 + (*mode == 's')) % 3 == 0 ? AP_PAD_RIGHT : bf % 20 < 4 ? AP_PAD_SQUARE : 0;
    if (TCBManajer_iTimer != err) { err = TCBManajer_iTimer; fprintf(stderr, "[LUTA] t=%d vida=%d,%d x=%d,%d\n", TCBManajer_iTimer, TCBManajer_Life[0], TCBManajer_Life[1], TCBManajer_PlayerXPos[0] >> 16, TCBManajer_PlayerXPos[1] >> 16); }
  }
  if (getenv("TCB_FPDBG")) { static int fd; extern int32_t NetSync_fingerprint(File *); extern int32_t NetSync_logicFingerprint(File *, int64_t); if (!fd && frame > 300) { fd = 1; char pth[600]; snprintf(pth, sizeof pth, "%s/assets/char01.pac", getenv("TCB_ROOT")); File *ff = File_new(pth);
    fprintf(stderr, "[FP] %s len=%lld fp=%d logic=%d\n", pth, (long long)File_length(ff), NetSync_fingerprint(ff), NetSync_logicFingerprint(ff, File_length(ff))); } }
  { static int shown; extern int8_t *ConnectionManajer_peerData; extern bool NetSync_iAmReference; extern int32_t NetSync_weakestMemMB;
    if (!shown && ConnectionManajer_peerData) { shown = 1; const uint8_t *p = (const uint8_t *)ConnectionManajer_peerData; int n = 0; for (int i = 0; i < 256; i++) n += (p[4 + i / 8] >> (i & 7)) & 1;
      fprintf(stderr, "[NET f=%d] em comum: %d lutadores; char00=%d char01=%d char02=%d; referencia=%s; menor memoria=%d MB\n", frame, n, p[4] & 1, (p[4] >> 1) & 1, (p[4] >> 2) & 1, NetSync_iAmReference ? "eu" : "o outro", (int)NetSync_weakestMemMB); } }
  if (md != last) { fprintf(stderr, "[LAN f=%d] md=%d iBluetoothOK=%d iBTErrMess=%d\n", frame, md, gw ? gw->iBluetoothOK : -9, TCBManajer_iBTErrMess); last = md; }
  if (md == 792 && !err) { err = 1; fprintf(stderr, "[LAN] ERRO: tela de erro (iBTErrMess=%d)\n", TCBManajer_iBTErrMess); }
}

/* TCB_EXTRA: o cartao antes de cada luta fecha sozinho. */
void tcb_test_pause(void) { static int n; if (getenv("TCB_EXTRA") && ExtraModes_pauseGame && ++n % 40 == 0) ExtraModes_done(); }

/* TCB_TEAM=n: versus em equipe n x n. Do menu principal entra na selecao do versus (1003) com TeamMode_size = n, aperta X a cada
 * 40 quadros (escolhe o personagem sob o cursor) e registra os estados e as escolhas, ate a luta. */
static void team_test(int frame, int n) {
  static int jumped, last = -1, lc0 = -1, lc1 = -1;
  if (!jumped) {
    if (frame < 150) return;
    g_pad = (frame % 60) < 4 ? AP_PAD_CROSS : 0;
    for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md == 264) {
      TCBManajer_iPlayMode = 2; TeamMode_size = n; TCBManajer_iPlayerNo = 0;
      t->md = 1003; t->lp = 0; jumped = frame; g_pad = 0; fprintf(stderr, "[TEAM f=%d] versus %dx%d\n", frame, n, n); break;
    }
    return;
  }
  { int k = (frame - jumped) % 40; static int picks;   /* entre escolhas anda o cursor (personagens diferentes) */
    g_pad = (k < 3 && frame - jumped > 120 && !getenv("TCB_NOPICK")) ? AP_PAD_CROSS : 0;
    if (last == 1014 && picks < 40) {   /* toque na seta da direita (480x272): proximo personagem */
      if (k == 20) { TCB_touch(0, 452.f, 125.f); picks++; } else if (k == 22) TCB_touch(1, 452.f, 125.f); }
    { int tr = 0; for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md == 246) tr = 1;
      if (tr) { if (k == 15) TCB_touch(0, 390.f * GS_H / 272.f, 248.f * GS_H / 272.f); else if (k == 17) TCB_touch(1, 390.f * GS_H / 272.f, 248.f * GS_H / 272.f); } }   /* configuracao do treino: "決定" */
    if (last == 1019) { if (k == 5) TCB_touch(0, 240.f, 136.f); else if (k == 7) TCB_touch(1, 240.f, 136.f); }   /* tela que espera qualquer toque */
    if (last == 1086) {   /* confirmacao: toque no botao (CheckDownBtn 410..480 x 280..320 no espaco 480x320 do jogo) */
      float sx, sy;
      { float sc = (float)GS_H / 320.f, off = ((float)GS_W / sc - 480.f) / 2.f; sx = (445.f + off) * sc; sy = 300.f * sc; }
      if (k == 10) TCB_touch(0, sx, sy); else if (k == 12) TCB_touch(1, sx, sy); } }
  int md = -1;
  for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if ((t->md >= 1000 && t->md < 1100) || (t->md >= 180 && t->md < 200) || (t->md >= 700 && t->md < 740)) { md = t->md; break; }
  if (md >= 700 && md < 740) g_pad = getenv("TCB_NOATK") ? 0 : (((frame / 6) % 2) ? AP_PAD_CROSS : AP_PAD_RIGHT);   /* na luta: ataca */
  if (md == 729 && n >= 2 && TCBManajer_bGameStart && TeamMode_cur && TCBManajer_Life) {   /* troca pelo toque no icone (canto sup. esq.), igual ao Java */
    static int tapAt, tapN, lastCur = -1, lastPT = -1;
    if (frame - tapAt >= 240 && tapN < 6) {
      if (getenv("TCB_SYNFULL")) TCBManajer_Synchro[0] = TCBManajer_SynchroMax[0];   /* angry cheio: Java nao deixa trocar */
      tapAt = frame; tapN++; TCB_touch(0, 40.f, 30.f);
      fprintf(stderr, "[TAP f=%d] toque no icone #%d: cur=%d PlayerType=%d Life=%d Synchro=%d/%d AngryOn=%d\n", frame, tapN, TeamMode_cur[0],
              TCBManajer_PlayerType[0], TCBManajer_Life[0], TCBManajer_Synchro[0], TCBManajer_SynchroMax[0], (int)TCBManajer_AngryOn[0]);
    } else if (frame - tapAt == 4) TCB_touch(1, 40.f, 30.f);
    if (frame - tapAt >= 1 && frame - tapAt <= 3 && getenv("TCB_TAPDBG"))
      fprintf(stderr, "[TAPDBG f=%d] st=%d,%d xy=%d,%d icon=%d,%d,%d,%d koWait=%d cnt=%d pno=%d lastTap=%lld\n", frame, TCBManajer_TouchesStatus[0], TCBManajer_TouchesStatus[1],
              TCBManajer_TouchesXPos[0], TCBManajer_TouchesYPos[0], TeamMode_iconX, TeamMode_iconY, TeamMode_iconW, TeamMode_iconH, (int)TeamMode_koWait[0],
              TeamMode_count[0], TCBManajer_iPlayerNo, (long long)TeamMode_lastTap);
    { static int koAt, lc1 = -1;   /* depois dos toques: KO do lado 1 (CPU) -> deve entrar o reserva apos ~1,2 s */
      if (getenv("TCB_KO") && tapN >= 2 && !koAt && frame - tapAt > 30) { koAt = frame; TCBManajer_Life[1] = 0; fprintf(stderr, "[KO f=%d] Life[1]=0 cur1=%d PlayerType1=%d\n", frame, TeamMode_cur[1], TCBManajer_PlayerType[1]); }
      if (koAt && TeamMode_cur[1] != lc1) { fprintf(stderr, "[KO f=%d] lado 1 cur=%d PlayerType=%d Life=%d (+%d quadros)\n", frame, TeamMode_cur[1], TCBManajer_PlayerType[1], TCBManajer_Life[1], frame - koAt); lc1 = TeamMode_cur[1]; } }
    if (TeamMode_cur[0] != lastCur || TCBManajer_PlayerType[0] != lastPT) {
      fprintf(stderr, "[TAP f=%d] lado 0 agora cur=%d PlayerType=%d Life=%d\n", frame, TeamMode_cur[0], TCBManajer_PlayerType[0], TCBManajer_Life[0]);
      lastCur = TeamMode_cur[0]; lastPT = TCBManajer_PlayerType[0]; }
  }
  if (md == 1006 && n >= 2 && getenv("TCB_TEAMFIX")) {   /* times fixos com personagens diferentes (exercita a pre-carga dos reservas) */
    TeamMode_roster[0][0] = 1; TeamMode_roster[0][1] = 0; TeamMode_roster[1][0] = 0; TeamMode_roster[1][1] = 1;
    TCBManajer_PlayerType[0] = 1; TCBManajer_PlayerType[1] = 0; }
  if (md != last || TeamMode_count[0] != lc0 || TeamMode_count[1] != lc1) {
    fprintf(stderr, "[TEAM f=%d] md=%d sel=%d count=%d/%d roster0=%d,%d roster1=%d,%d PlayerType=%d,%d\n", frame, md, TCBManajer_iChrSelectPlayer,
            TeamMode_count[0], TeamMode_count[1], TeamMode_roster[0][0], TeamMode_roster[0][1], TeamMode_roster[1][0], TeamMode_roster[1][1],
            TCBManajer_PlayerType[0], TCBManajer_PlayerType[1]);
    last = md; lc0 = TeamMode_count[0]; lc1 = TeamMode_count[1];
    if (md == 1018) for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md == 1018) {
      int nb = TCBManajer_bCharIndex ? J2C_ALEN(TCBManajer_bCharIndex) : 0; char b1[200] = "", b2[200] = "";
      for (int i = 0; i < nb && i < 14; i++) { char x[16]; snprintf(x, sizeof x, "%d,", TCBManajer_bCharIndex[i]); strcat(b1, x);
        snprintf(x, sizeof x, "%d,", TCBManajer_newMenuOrder ? TCBManajer_newMenuOrder[i] : -9); strcat(b2, x); }
      fprintf(stderr, "[SEL] work0=%d cstatus=%d n=%d bCharIndex=%s newMenuOrder=%s\n", t->_work[0], TCBManajer_cstatusCount, nb, b1, b2); break; }
  }
}

/* TCB_MODESEL=n: escolhe o modo n (0 arcade, 1 tournament, 2 mission 100, 3 events) no menu de modos, pelo caminho real (estado 272 ->
 * loadMenu -> dialogo -> selecao -> luta), so com o controle. TCB_MODETOUCH=1: escolhe por toque. */
static int g_modeUi;
void tcb_test_ui_frame(void) {
  const char *m = getenv("TCB_MODESEL"); if (!m) return;
  int n = atoi(m), k = g_modeUi++; g_pad = 0;
  if (k % 60 == 0) fprintf(stderr, "[MODE ui=%d] mode=%d started=%d\n", k, ExtraModes_mode, ExtraModes_started);
  if (getenv("TCB_SHOT_UI") && k % 60 == 30) tcb_shot_now();      /* captura o menu de modos */
  if (k < 20) return;
  if (ExtraModes_started) { int q = (k - 20) % 40; g_pad = q < 4 ? AP_PAD_RIGHT : (q >= 20 && q < 24) ? AP_PAD_CROSS : 0; return; }
  int step = (k - 20) / 12, on = (k - 20) % 12 < 4;
  if (step < n) g_pad = on ? AP_PAD_DOWN : 0; else if (step == n || step >= n + 3) g_pad = on ? AP_PAD_CROSS : 0;
}
static void mode_test(int frame) {
  static int jumped, last = -1;
  g_modeUi = 0;
  if (!jumped) {
    if (frame < 150) return;
    g_pad = (frame % 60) < 4 ? AP_PAD_CROSS : 0;
    for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md == 264) {
      TCBManajer_PlayerType[0] = 0; t->md = 272; t->lp = 0; t->_work[11] = 0; TCBManajer_iFade = 0; jumped = frame; g_pad = 0; fprintf(stderr, "[MODE f=%d] menu de modos\n", frame); break;
    }
    return;
  }
  for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md == 284 && ExtraModes_mode && !ExtraModes_started) { t->md = 185; t->lp = 0; } else if (t->md == 192) { t->md = 193; t->lp = 0; }   /* pula a selecao de personagem e a espera da tela de cartas */
  int k = (frame - jumped) % 40; g_pad = k < 3 ? AP_PAD_CROSS : 0;
  { float sc = (float)GS_H / 320.f, off = ((float)GS_W / sc - 480.f) / 2.f;
    if (last == 1086 && k == 10) TCB_touch(0, (445.f + off) * sc, 300.f * sc); else if (last == 1086 && k == 12) TCB_touch(1, (445.f + off) * sc, 300.f * sc);
    if ((last == 1019 || last == 385) && k == 25) TCB_touch(0, GS_W / 2.f, GS_H / 2.f); else if ((last == 1019 || last == 385) && k == 27) TCB_touch(1, GS_W / 2.f, GS_H / 2.f); }
  int md = -1; for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md != 676 && t->md != 806) { md = t->md; break; }
  if (md != last) { fprintf(stderr, "[MODE f=%d] md=%d mode=%d started=%d gs=%d\n", frame, md, ExtraModes_mode, ExtraModes_started, (int)TCBManajer_bGameStart); last = md; }
}

/* TCB_AUTOCARD=custo: com o save carregado, roda a selecao automatica de cartas (3 tipos) e mostra nivel e custo de cada escolhida. */
static void autocard_test(int cost) {
  TCBManajer *m = (TCBManajer *)TCB_manager(); GameData *g = m->pGameData; GlobalWork *gw = Utility_GetGlobalWork();
  for (int i = 1; i < 90; i++) if (TCBManajer_ConfigData[11000 + i]) { int l = TCBManajer_GetCardLevel(m, gw, i), x = g->piGameDataXSize[170 + i]; const uint8_t *q = (const uint8_t *)g->piGameData + g->piGameDataPos[170 + i] + x * 48;
    fprintf(stderr, "[CARTA] %d bruto=%d nivel=%d xsize=%d custo=%d\n", i, TCBManajer_ConfigData[11000 + i], l, x, (int16_t)(q[l * 2] | q[l * 2 + 1] << 8)); }
  for (int t = 0; t < 3; t++) { AutoCardTask *a = AutoCardTask_new(m, m); a->_cost_max = cost; a->_type = t; uint32_t t0 = (uint32_t)ap_plat_ticks_ms(); AutoCardTask_run(a);
    fprintf(stderr, "[AUTO] tipo %d custo %d erro=%d valor=%d %lld ms:", t, cost, a->iError, a->_iCardBufVal, (long long)((uint32_t)ap_plat_ticks_ms() - t0)); for (int i = 0; i < 8; i++) fprintf(stderr, " %d", AutoCardTask_get(a, i)); fprintf(stderr, "\n"); }
}
void tcb_test_frame(int frame) {
  if (getenv("TCB_AUTOCARD")) { if (frame == 400) autocard_test(atoi(getenv("TCB_AUTOCARD"))); return; }
  if (getenv("TCB_MODESEL")) { mode_test(frame); return; }
  if (getenv("TCB_MENU")) {   /* N = item do menu principal (5 = opcoes, 6 = loja, 7 = sala de musica); 99 = lista de eventos */
    static int st, last = -1; int n = atoi(getenv("TCB_MENU")); int md = -1;
    if (!st) g_pad = frame >= 150 && (frame % 60) < 4 ? AP_PAD_CROSS : 0;
    for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) {
      if (!st && t->md == 264) {
        st = frame; g_pad = 0; fprintf(stderr, "[MENU f=%d] item %d\n", frame, n);
        if (n == 99) {
          J2CList *l = ExtraModes_loadEvents();
          for (int i = 0; i < J2CList_size(l); i++) { Event *e = (Event *)J2CList_get(l, i); fprintf(stderr, "[MENU] evento %s disponivel=%d\n", e->name, ExtraModes_eventAvailable(e)); }
          ExtraModes_buildEventMenu();
        } else { TCBManajer_tcbNow = t; TCBManajer_loadMenu(GlobalWork_getTCBM(Utility_GetGlobalWork()), Utility_GetGlobalWork(), n); }
      }
      if (t->md != 676 && t->md != 806 && md < 0) md = t->md;
    }
    if (st && md != last) { last = md; fprintf(stderr, "[MENU f=%d] md=%d parado=%d bgm=%d\n", frame, md, (int)Utility_GetGlobalWork()->bRenderStop, (int)TCBManajer_iPlayBGMNo); }
    return;
  }
  if (getenv("TCB_MSTAGE")) {   /* abre o carrossel de cenario (MenuStage -> MenuKit.arrowButton/Chevron) */
    if (frame == 400 && atoi(getenv("TCB_MSTAGE")) == 2) { MusicMenu_show((Context *)Utility_activ, "bgm_03", 1.f, NULL); return; }   /* 2 = menu de musica */
    if (frame == 400) { MenuStage_MBackno((Context *)Utility_activ); fprintf(stderr, "[MSTAGE f=%d] aberto\n", frame); }
    return;
  }
  if (getenv("TCB_TOURN")) {   /* abre a chave do torneio (ExtraModes.buildFightCard -> TournamentBracketView) */
    int at = atoi(getenv("TCB_TOURN")); if (at < 200) at = 400;
    if (frame == at) {
      int32_t *avail = J2C_NEWARR(int32_t, 5); for (int i = 0; i < 5; i++) avail[i] = i;
      ExtraModes_mode = 1; ExtraModes_begin(1, 2, avail);
      fprintf(stderr, "[TOURN f=%d] rounds=%d size=%d playerSlot=%d aiWin0=%p\n", frame, ExtraModes_tRounds, ExtraModes_tSize, ExtraModes_playerSlot, (void *)(ExtraModes_aiWin ? ExtraModes_aiWin[0] : NULL));
      ExtraModes_showFightCard(0); fprintf(stderr, "[TOURN f=%d] showFightCard ok\n", frame);
    }
    return;
  }
  if (getenv("TCB_KBTEST") && frame == 150) {     /* teclado proprio (OnScreenKeyboard): abre o dialogo do IP para ver o desenho */
    const char **h = J2C_NEWARR(const char *, 2); h[0] = "192.168.0.1"; h[1] = "25565"; bool *nm = J2C_NEWARR(bool, 2); nm[1] = true;
    OnScreenKeyboard *kb = OnScreenKeyboard_new(Utility_activ, h, NULL, nm);
    AlertDialogBuilder *bd = AlertDialogBuilder_new(NULL); AlertDialogBuilder_setTitle(bd, "Enter Server IP"); AlertDialogBuilder_setView(bd, OnScreenKeyboard_view(kb));
    AlertDialogBuilder_setPositiveButton(bd, "OK", NULL, NULL); AlertDialogBuilder_setNegativeButton(bd, "Cancel", NULL, NULL); AlertDialogBuilder_show(bd);
  }
  { const char *lan = getenv("TCB_LAN"); if (lan) { lan_test(frame, lan); return; } }
  { const char *tm = getenv("TCB_TEAM"); if (tm) { team_test(frame, atoi(tm)); return; } }
  const char *ab = getenv("TCB_AUTOBATTLE"); if (!ab) return;
  if (!g_jumped) {
    if (frame < 150) return;
    g_pad = (frame % 60) < 4 ? AP_PAD_CROSS : 0;     /* passa o titulo ate o menu principal */
    for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md == 264) {
      if (getenv("TCB_STAGE")) PreBattle_stage = atoi(getenv("TCB_STAGE"));
      NewsData_draw = false; TCBManajer_iPlayMode = getenv("TCB_PLAYMODE") ? atoi(getenv("TCB_PLAYMODE")) : 2; TCBManajer_iStage = 0; TCBManajer_iPlayerNo = 0; TCBManajer_iDifficulty = 2;
      TCBManajer_PlayerType[0] = atoi(ab); TCBManajer_PlayerType[1] = atoi(getenv("TCB_ENEMY") ? getenv("TCB_ENEMY") : "1");
      if (getenv("TCB_EXTRA")) { ExtraModes_mode = atoi(getenv("TCB_EXTRA")); ExtraModes_started = false; TCBManajer_iMissionClear = 1; }   /* 1 torneio, 2 Mission 100 */
      t->md = 185; t->lp = 0; g_jumped = 1; g_jframe = frame; fprintf(stderr, "[T f=%d] salto para a luta: char %s\n", frame, ab); break;
    }
    return;
  }
  for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md == 192) { t->md = 193; t->lp = 0; }
  if (g_jumped == 1) { g_jumped = 2; g_pad = 0; }
  if (getenv("TCB_RESTART")) {   /* fim de luta -> "retry" no resultado (405 -> 406 -> 712): stage/bobj devem voltar */
    static int lastmd = -1, restarts, koAt;
    for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) {
      if (t->md == 729 && TCBManajer_bGameStart) { if (!koAt) koAt = frame; if (frame - koAt > 300 && restarts < 2) { koAt = 0; t->md = 404; t->lp = 0; t->_work[14] = 1; fprintf(stderr, "[RS f=%d] fim forcado -> 404\n", frame); } }
      if (t->md >= 400 && t->md <= 406) { koAt = 0; t->_work[14] = 1; }
      if (t->md >= 400 && t->md < 420 && t->md != lastmd) { fprintf(stderr, "[RS f=%d] md=%d\n", frame, t->md); lastmd = t->md; }
      if (t->md == 406 && lastmd != 4060) { restarts++; lastmd = 4060; fprintf(stderr, "[RS f=%d] retry #%d iBackNo=%d iStage=%d\n", frame, restarts, TCBManajer_iBackNo, TCBManajer_iStage); }
    }
    g_pad = (frame % 30) < 3 ? AP_PAD_CROSS : 0;
    { static int tap; if (++tap % 45 == 0) TCB_touch(0, 240.f * GS_H / 272.f, 200.f * GS_H / 272.f); else if (tap % 45 == 2) TCB_touch(1, 240.f * GS_H / 272.f, 200.f * GS_H / 272.f); }
  }
  { static int sd; extern void TCB_test_setstage(int); if (getenv("TCB_STAGE") && !sd && g_jumped && frame > g_jframe && !TCBManajer_bGameStart) { sd = 1; TCB_test_setstage(atoi(getenv("TCB_STAGE"))); fprintf(stderr, "[T f=%d] stage forcado %s\n", frame, getenv("TCB_STAGE")); } }
  if (frame % 100 == 0) { char b[80]; int k = 0, n = 0; for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t && n < 6; t = t->next, n++) k += snprintf(b + k, sizeof b - k, "%d,", (int)t->md); fprintf(stderr, "[T f=%d] md=%s gs=%d\n", frame, b, (int)TCBManajer_bGameStart); }
  g_pad = 0;
  if (!TCBManajer_bGameStart || !TCBManajer_tcbPlayer || !TCBManajer_tcbPlayer[0] || !TCBManajer_tcbPlayer[1]) { g_fight = -1; g_pad = (frame % 50) < 4 ? AP_PAD_CROSS : 0; log_state(frame); return; }
  if (g_fight < 0) { g_fight = frame; fprintf(stderr, "[T f=%d] luta iniciada\n", frame); }
  int bf = frame - g_fight;
  if (getenv("TCB_OBJDUMP") && bf == atoi(getenv("TCB_OBJDUMP"))) {   /* prio/acttype dos objetos (mapa de camadas p/ estereo) */
    TCBManajer *tm = (TCBManajer *)TCB_manager(); ObjReq *o = tm->pObjReqBuffer;
    for (int i = 0; i < tm->iObjNum && o; i++, o = o->next) {
      if (o->prio == -1) continue;
      const char *who = ""; for (int p = 0; p < 2; p++) if (TCBManajer_tcbPlayer[p] && TCBManajer_tcbPlayer[p]->obj == o) who = p ? "P1" : "P0";
      for (int b = 0; b < 3; b++) if (TCBManajer_tcbBack && TCBManajer_tcbBack[b] && TCBManajer_tcbBack[b]->obj == o) who = b == 0 ? "BACK0" : b == 1 ? "BACK1" : "BACK2";
      fprintf(stderr, "[OBJ] prio=%d actprio=%d acttype=%06x x=%d y=%d ano=%d img=%d flag=%x %s\n", o->prio, o->iActPrio, o->acttype, o->x >> 16, o->y >> 16, o->ano, o->img, o->wObjFlag, who);
    }
  }
  if (getenv("TCB_WIN") && bf > 30) {   /* vence cada round: inimigo com 1 de vida, colado no jogador; avisa se a luta parar */
    static int rd = -9, stg = -9; if (TCBManajer_Life[1] > 1) TCBManajer_Life[1] = 1;

    if (bf % 90 == 58) { TCBManajer_PlayerXPos[1] = TCBManajer_PlayerXPos[0] + (64 << 16); TCBManajer_PlayerYPos[1] = TCBManajer_PlayerYPos[0]; }
    if (TCBManajer_iRound != rd || TCBManajer_iStage != stg) { rd = TCBManajer_iRound; stg = TCBManajer_iStage; fprintf(stderr, "[WIN f=%d] bat=%d luta %d, round %d\n", frame, TCB_inBattle(), stg + 1, rd); }
  }
  { static int gpd; extern void TCB_test_gamepad(void); if (!gpd && bf >= 2) { gpd = 1; TCB_test_gamepad(); } }
  Utility_useM = false; TCBManajer_useGP = true;                  /* entrada por controle (nao toque) */
  if (bf == 8) { TCBManajer *tm = (TCBManajer *)TCB_manager(); fprintf(stderr, "[T] padID=%d,%d,%d,%d,%d,%d,%d count=%d\n", tm->padID ? tm->padID[0] : -9, tm->padID ? tm->padID[1] : -9, tm->padID ? tm->padID[2] : -9, tm->padID ? tm->padID[3] : -9, tm->padID ? tm->padID[4] : -9, tm->padID ? tm->padID[5] : -9, tm->padID ? tm->padID[6] : -9, (int)Controller_GetCount(tm->controller)); }
  const char *edge = getenv("TCB_EDGE");
  static int armedBf = -1;
  if (StageLimit_armed && armedBf < 0) armedBf = bf;
  bool edge2 = edge && atoi(edge) == 2;                             /* EDGE=2 espera o StageLimit armar (roundStart) para usar o LIMIT */
  if ((!edge || atoi(edge)) && (edge2 ? (armedBf >= 0 && bf - armedBf < 20) : (bf >= 20 && bf < 40))) {              /* encosta os dois na borda direita (inimigo na ponta, jogador 80 px antes) */
    if (edge && atoi(edge) == 2 && TCBManajer_iBaseXPos != StageLimit_baseMax) { /* TCB_EDGE=2: leva a camera a borda atual (fim do cenario ou LIMIT do StageLimit) */
      int d = StageLimit_baseMax - TCBManajer_iBaseXPos;
      TCBManajer_iBaseXPos += d; TCBManajer_iBackXPos += d;
      for (int i = 0; i < 3; i++) TCBManajer_iBackXPosSprite[i] += d;
    }
    int right = TCBManajer_iBackXPos + 31391744 - (40 << 16);        /* borda direita da tela, em 16.16 */
    TCBManajer_PlayerXPos[1] = right; TCBManajer_PlayerXPos[0] = right - (80 << 16);
    if (TCBManajer_tcbPlayer[0]->obj) TCBManajer_tcbPlayer[0]->obj->x = TCBManajer_PlayerXPos[0];
    if (TCBManajer_tcbPlayer[1]->obj) TCBManajer_tcbPlayer[1]->obj->x = TCBManajer_PlayerXPos[1];
  }
  const char *btn = getenv("TCB_BTN"); int st = getenv("TCB_BTN_START") ? atoi(getenv("TCB_BTN_START")) : 60;
  if (btn && bf >= st && ((bf - st) % 90) < (strpbrk(btn, "2468") ? 40 : 4)) { for (const char *c = btn; *c; c++) g_pad |= btn_bit(*c); }
  if (getenv("TCB_SEQ") && bf >= st) {   /* sequencia de botoes, 4 quadros cada, repetida a cada 150: TCB_SEQ="2,26,6,6z" (direcoes 2 4 6 8) */
    const char *c = getenv("TCB_SEQ"); int want = ((bf - st) % 150) / 4, at = 0; g_pad = 0; if (getenv("TCB_KI")) TCBManajer_Synchro[0] = atoi(getenv("TCB_KI"));
    for (; *c; c++) { if (*c == ',') at++; else if (at == want) g_pad |= btn_bit(*c); }
    static int la = -1; int an = TCBManajer_tcbPlayer[0]->obj ? (int)TCBManajer_tcbPlayer[0]->obj->ano : -1; if (an != la) { la = an; fprintf(stderr, "[SEQ bf=%d] md=%d ano=%d vida=%d dist=%d cancel=%d\n", bf, (int)TCBManajer_tcbPlayer[0]->md, an, (int)TCBManajer_Life[1], (int)((TCBManajer_PlayerXPos[1] - TCBManajer_PlayerXPos[0]) >> 16), (int)TCBManajer_CancelTime[0]); }
  }
  if (getenv("TCB_TRANSF") && (bf == 5 || bf % 100 == 99)) {   /* confere os dados do lutador em uso (a transformacao nao pode passar para a luta seguinte) */
    GameData *g = ((TCBManajer *)TCB_manager())->ChrGameData[3]; unsigned h = 0; for (int i = 0; g && g->piGameData && i < 400; i++) h = h * 31 + (unsigned)g->piGameData[i];
    fprintf(stderr, "[TRANSF bf=%d] registrado %d, em uso %d, dados %08x\n", bf, (int)TCBManajer_LoadData[3], (int)FormCache_curChar(3), h);
  }
  if (getenv("TCB_TRANSF") && bf >= 60) {   /* carrega a energia com a raiva cheia (bf 60) e depois leva dano (bf 300): mostra quando o personagem do jogador muda */
    static int lc = -99; TCB *p = TCBManajer_tcbPlayer[0];
    if (bf == 60 && p) { TCBManajer_AngryOn[0] = true; TCBManajer_Synchro[0] = TCBManajer_SynchroMax[0]; p->md = 902; p->lp = 0; }
    if (bf == 300 && *getenv("TCB_TRANSF") != '2') { TCBManajer_Life[0] = 10; TCBManajer_SYNCHRO_DEC(TCB_manager(), Utility_GetGlobalWork(), 0, 1); }
    if (FormCache_curChar(3) != lc) { lc = FormCache_curChar(3); fprintf(stderr, "[TRANSF bf=%d] personagem %d\n", bf, lc); }
  }
  if (getenv("TCB_MOVES") && bf >= 60) {   /* dispara cada golpe da tabela (HDAT 4), um a cada 150 quadros: animacoes pelas quais passou e dano */
    static const int T[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 15, 16, 17 }; extern void tcb_shot_now(void);
    static char an[300]; static int dmg, l0, la; int i = (bf - 60) / 150, k = (bf - 60) % 150; TCB *tp = TCBManajer_tcbPlayer[0]; g_pad = 0;
    if (i < (int)(sizeof T / sizeof *T) && tp && tp->obj) {
      if (k == 0) { TCBManajer_PlayerXPos[0] = TCBManajer_iBackXPos + (150 << 16); TCBManajer_PlayerXPos[1] = TCBManajer_PlayerXPos[0] + (atoi(getenv("TCB_MOVES")) << 16); TCBManajer_Life[1] = 100; }
      if (k == 4) { dmg = 0; l0 = TCBManajer_Life[1]; an[0] = 0; la = -1; TCBManajer_SpecialType[0] = T[i]; tp->md = T[i] >= 9 && T[i] <= 12 ? 923 : 880; tp->lp = 0; }
      if (k > 4 && tp->obj->ano != la && strlen(an) < 280) { la = tp->obj->ano; sprintf(an + strlen(an), " %d@%d", la, k - 4); }
      if (k > 4) { if (TCBManajer_Life[1] < l0) dmg += l0 - TCBManajer_Life[1]; l0 = TCBManajer_Life[1]; }
      if (k == 24 || k == 44 || k == 74) tcb_shot_now();
      if (k == 149) fprintf(stderr, "[GOLPE %d] dano=%d ano:%s\n", T[i], dmg, an);
    }
  }
  if (getenv("TCB_PUSH") && bf >= atoi(getenv("TCB_PUSH"))) {   /* colisao: paineis de ataque e de ki (tarefa 620); nenhum botao automatico, use TCB_KEYS */
    TCBManajer *tm = (TCBManajer *)TCB_manager(); GlobalWork *gw = Utility_GetGlobalWork(); static int c0 = -1;
    if (bf == atoi(getenv("TCB_PUSH")) && tm && gw) { TCBManajer__TaskMake(tm, gw, 620, 13634); TCBManajer_iMarkVisible = 1; }
    if (TCBManajer_iPushCounter[0] != c0) { c0 = TCBManajer_iPushCounter[0]; fprintf(stderr, "[PUSH f=%d] contador=%d\n", frame, c0); }
    if (getenv("TCB_PUSHMIX")) {   /* um painel de cada cor, alternados; mostra quantos restam */
      static int g0 = -1, r0 = -1; int g = 0, r = 0, i = 0;
      for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md == 625) {
        if (bf == atoi(getenv("TCB_PUSH")) + atoi(getenv("TCB_PUSHMIX"))) t->_work[7] = i++ & 1;
        if (t->_work[7]) r++; else g++;
      }
      if (g != g0 || r != r0) { g0 = g; r0 = r; fprintf(stderr, "[PUSH f=%d] verdes=%d vermelhos=%d\n", frame, g, r); }
    }
    g_pad = 0; return;
  }
  if (getenv("TCB_ICON")) {   /* icone do personagem: raiva cheia no quadro N; aperte Q com TCB_KEYS */
    static int on = -1; if (bf == atoi(getenv("TCB_ICON"))) TCBManajer_Angry[0] = 100;
    if ((int)TCBManajer_AngryOn[0] != on) { on = TCBManajer_AngryOn[0]; fprintf(stderr, "[ICON f=%d] AngryOn=%d Angry=%d\n", frame, on, TCBManajer_Angry[0]); }
    g_pad = 0; return;
  }
  if (getenv("TCB_CLASH")) {   /* paineis do choque de poderes (tarefa 670, como em TCBManajer.Game) no quadro N da luta; o controle leva o cursor ao painel 1 e aperta X */
    int at = atoi(getenv("TCB_CLASH")); TCBManajer *tm = (TCBManajer *)TCB_manager(); GlobalWork *gw = Utility_GetGlobalWork();
    if (bf == at && tm && gw) { TCBManajer__TKilx(tm, gw, 12624, 12624); TCBManajer__TaskMake(tm, gw, getenv("TCB_CLASH_TASK") ? atoi(getenv("TCB_CLASH_TASK")) : 670, 12624)->_work[0] = 0; TCBManajer_iMarkVisible = 1; }
    if (getenv("TCB_CLASH_TASK") && bf >= at) { static int n; if (TCBManajer_bEventValueBuf[0] != 0) { n++; TCBManajer_bEventValueBuf[0] = 0; fprintf(stderr, "[TAP k=%d] toques=%d\n", bf - at, n); } }   /* 668 = disputa de poder */
    if (getenv("TCB_TAPS")) {   /* so aperta A (X no PSP); mostra o resultado dos paineis */
      if (bf >= at) { int k = bf - at; static int ks = -99; g_pad = k >= 30 && k % 12 < 4 ? AP_PAD_CROSS : 0; if (TCBManajer_iKeylockStatus != ks) { ks = TCBManajer_iKeylockStatus; fprintf(stderr, "[CLASH k=%d] iKeylockStatus=%d\n", k, ks); } return; }
    }
    if (bf >= at) { int k = bf - at; g_pad = k >= 30 && k < 44 ? AP_PAD_LEFT : k >= 70 && k < 74 ? AP_PAD_CROSS : 0; log_state(frame); return; }
  }
  { const char *sa = getenv("TCB_SHOT_AT"); extern void tcb_shot_now(void); if (sa) { char tok[16]; snprintf(tok, sizeof tok, ",%d,", bf); char *hay = (char *)malloc(strlen(sa) + 3); sprintf(hay, ",%s,", sa); if (strstr(hay, tok)) tcb_shot_now(); free(hay); } }
  if (getenv("TCB_MEM") && (bf == 150 || bf % 600 == 0)) { char t[16]; snprintf(t, sizeof t, "bf=%d", bf); mem_report(t); if (bf == 150) { extern void tcb_malloc_dump(void), ap_tex_dump(void); tcb_malloc_dump(); ap_tex_dump();
#ifdef TCB_MEMTRACE
    { extern void J2C_mem_trace_top(int); J2C_mem_trace_top(30); }
#ifdef TCB_MEMBIG
    { extern void J2C_mem_big_dump(size_t); J2C_mem_big_dump(200000); }
#endif
#endif
    } }
  log_state(frame);
}
#endif
#if defined(TCB_MALLOC_WRAP) && defined(_WIN32)
/* Diagnostico (-DTCB_MALLOC_WRAP + -Wl,--wrap=malloc,--wrap=calloc,--wrap=realloc,--wrap=free): bytes vivos por chamador. */
#include <malloc.h>
void *__real_malloc(size_t); void *__real_calloc(size_t, size_t); void *__real_realloc(void *, size_t); void __real_free(void *);
#define MW_N 4096
static struct { void *ra; long long bytes; long n; } g_mw[MW_N];
static volatile long g_mwLock;
static long long g_mwTotal;
static void mw_add(void *ra, long long d) {
  while (__sync_lock_test_and_set(&g_mwLock, 1)) {}
  g_mwTotal += d;
  unsigned h = (unsigned)((uintptr_t)ra >> 2) % MW_N;
  for (int k = 0; k < MW_N; k++, h = (h + 1) % MW_N) if (g_mw[h].ra == ra || !g_mw[h].ra) { g_mw[h].ra = ra; g_mw[h].bytes += d; g_mw[h].n += d > 0 ? 1 : -1; break; }
  __sync_lock_release(&g_mwLock);
}
/* cada bloco guarda o chamador num cabecalho de 16 bytes */
void *__wrap_malloc(size_t n) { void **p = __real_malloc(n + 16); if (!p) return NULL; p[0] = __builtin_return_address(0); p[1] = (void *)(uintptr_t)n; p[2] = (void *)0x4D57A11Cu; mw_add(p[0], (long long)n); return (char *)p + 16; }
void *__wrap_calloc(size_t a, size_t b) { size_t n = a * b; void **p = __real_calloc(1, n + 16); if (!p) return NULL; p[0] = __builtin_return_address(0); p[1] = (void *)(uintptr_t)n; p[2] = (void *)0x4D57A11Cu; mw_add(p[0], (long long)n); return (char *)p + 16; }
void __wrap_free(void *q) { if (!q) return; void **p = (void **)((char *)q - 16); if (p[2] != (void *)0x4D57A11Cu) { __real_free(q); return; } p[2] = 0; mw_add(p[0], -(long long)(uintptr_t)p[1]); __real_free(p); }
void *__wrap_realloc(void *q, size_t n) {
  if (!q) return __wrap_malloc(n);
  void **p = (void **)((char *)q - 16); if (p[2] != (void *)0x4D57A11Cu) return __real_realloc(q, n); void *ra = p[0]; size_t o = (size_t)(uintptr_t)p[1];
  void **np = __real_realloc(p, n + 16); if (!np) return NULL;
  mw_add(ra, -(long long)o); np[1] = (void *)(uintptr_t)n; mw_add(ra, (long long)n); return (char *)np + 16;
}
void tcb_malloc_dump(void) {
  fprintf(stderr, "[MW] total=%lldKB\n", g_mwTotal >> 10);
  for (int r = 0; r < 25; r++) { int best = -1; for (int i = 0; i < MW_N; i++) if (g_mw[i].ra && g_mw[i].bytes > 0 && (best < 0 || g_mw[i].bytes > g_mw[best].bytes)) best = i;
    if (best < 0) break; fprintf(stderr, "[MW] %p %lldKB n=%ld\n", g_mw[best].ra, g_mw[best].bytes >> 10, g_mw[best].n); g_mw[best].bytes = -g_mw[best].bytes; }
  for (int i = 0; i < MW_N; i++) if (g_mw[i].bytes < 0) g_mw[i].bytes = -g_mw[i].bytes;
}
#else
void tcb_malloc_dump(void) {}
#endif
