/* test_battle.c - driver de teste (PC): TCB_AUTOBATTLE=<char> pula do menu para uma luta, encosta os lutadores na borda direita
 * do stage, aperta um botao (TCB_BTN=z|x|a|s) e registra os estados dos lutadores e dos objetos dos slots 1/2 (fundo e bobj).
 *   TCB_AUTOBATTLE=0  TCB_BTN=a  TCB_EDGE=1(padrao)  TCB_BTN_START=<frames apos o inicio da luta>
 * Sem TCB_AUTOBATTLE nao faz nada. */
#ifndef __PSP__
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "android_psp.h"
#include "j2c_all.h"
#include "game_boot.h"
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
  char b[1400]; int k = 0; unsigned long h = 1469598103u;
  for (int p = 0; p < 2; p++) {
    TCB *tp = TCBManajer_tcbPlayer ? TCBManajer_tcbPlayer[p] : NULL; if (!tp || !tp->obj) continue;
    k += snprintf(b + k, sizeof b - k, "P%d[md=%d ano=%d sx=%d] ", p, (int)tp->md, (int)tp->obj->ano, (int)((TCBManajer_PlayerXPos[p] - TCBManajer_iBackXPos) >> 16));
  }
  int n1 = 0, n2 = 0;
  for (ObjReq *o = t->pObjReqBuffer; o; o = o->next) {
    int at = o->acttype & ~1044480;
    if (at != 1 && at != 2) continue;
    if (at == 1) n1++; else n2++;
    k += snprintf(b + k, sizeof b - k, "{s%d ano=%d img=%d apt=%d pat=%d fl=%x a=%d x=%d y=%d} ", at, (int)o->ano, (int)o->img, (int)o->apt, (int)o->pat, (unsigned)o->wActFlag, (int)o->iAlpha, (int)(o->x >> 16), (int)(o->y >> 16));
  }
  if (getenv("TCB_TASKS")) { k += snprintf(b + k, sizeof b - k, "T:"); for (TCB *tt = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; tt; tt = tt->next) k += snprintf(b + k, sizeof b - k, "%d,", (int)tt->md); }
  for (int i = 0; i < k; i++) h = (h ^ (unsigned char)b[i]) * 16777619u;
  if (h == g_lastHash) return;
  g_lastHash = h;
  fprintf(stderr, "[T f=%d bf=%d] n1=%d n2=%d %s\n", frame, frame - g_fight, n1, n2, b);
}

void tcb_test_frame(int frame) {
  const char *ab = getenv("TCB_AUTOBATTLE"); if (!ab) return;
  if (!g_jumped) {
    if (frame < 150) return;
    g_pad = (frame % 60) < 4 ? AP_PAD_CROSS : 0;     /* passa o titulo ate o menu principal */
    for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md == 264) {
      if (getenv("TCB_STAGE")) PreBattle_stage = atoi(getenv("TCB_STAGE"));
      TCBManajer_iPlayMode = 2; TCBManajer_iStage = 0; TCBManajer_iPlayerNo = 0; TCBManajer_iDifficulty = 2;
      TCBManajer_PlayerType[0] = atoi(ab); TCBManajer_PlayerType[1] = atoi(getenv("TCB_ENEMY") ? getenv("TCB_ENEMY") : "1");
      t->md = 185; t->lp = 0; g_jumped = 1; g_jframe = frame; fprintf(stderr, "[T f=%d] salto para a luta: char %s\n", frame, ab); break;
    }
    return;
  }
  for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t; t = t->next) if (t->md == 192) { t->md = 193; t->lp = 0; }
  if (g_jumped == 1) { g_jumped = 2; g_pad = 0; }
  { static int sd; extern void TCB_test_setstage(int); if (getenv("TCB_STAGE") && !sd && g_jumped && frame > g_jframe && !TCBManajer_bGameStart) { sd = 1; TCB_test_setstage(atoi(getenv("TCB_STAGE"))); fprintf(stderr, "[T f=%d] stage forcado %s\n", frame, getenv("TCB_STAGE")); } }
  if (frame % 100 == 0) { char b[80]; int k = 0, n = 0; for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t && n < 6; t = t->next, n++) k += snprintf(b + k, sizeof b - k, "%d,", (int)t->md); fprintf(stderr, "[T f=%d] md=%s gs=%d\n", frame, b, (int)TCBManajer_bGameStart); }
  g_pad = 0;
  if (!TCBManajer_bGameStart || !TCBManajer_tcbPlayer || !TCBManajer_tcbPlayer[0] || !TCBManajer_tcbPlayer[1]) { g_fight = -1; g_pad = (frame % 50) < 4 ? AP_PAD_CROSS : 0; log_state(frame); return; }
  if (g_fight < 0) { g_fight = frame; fprintf(stderr, "[T f=%d] luta iniciada\n", frame); }
  int bf = frame - g_fight;
  { static int gpd; extern void TCB_test_gamepad(void); if (!gpd && bf >= 2) { gpd = 1; TCB_test_gamepad(); } }
  Utility_useM = false; TCBManajer_useGP = true;                  /* entrada por controle (nao toque) */
  if (bf == 8) { TCBManajer *tm = (TCBManajer *)TCB_manager(); fprintf(stderr, "[T] padID=%d,%d,%d,%d,%d,%d,%d count=%d\n", tm->padID ? tm->padID[0] : -9, tm->padID ? tm->padID[1] : -9, tm->padID ? tm->padID[2] : -9, tm->padID ? tm->padID[3] : -9, tm->padID ? tm->padID[4] : -9, tm->padID ? tm->padID[5] : -9, tm->padID ? tm->padID[6] : -9, (int)Controller_GetCount(tm->controller)); }
  const char *edge = getenv("TCB_EDGE");
  if ((!edge || atoi(edge)) && bf >= 20 && bf < 40) {              /* encosta os dois na borda direita (inimigo na ponta, jogador 80 px antes) */
    int right = TCBManajer_iBackXPos + 31391744 - (40 << 16);        /* borda direita da tela, em 16.16 */
    TCBManajer_PlayerXPos[1] = right; TCBManajer_PlayerXPos[0] = right - (80 << 16);
    if (TCBManajer_tcbPlayer[0]->obj) TCBManajer_tcbPlayer[0]->obj->x = TCBManajer_PlayerXPos[0];
    if (TCBManajer_tcbPlayer[1]->obj) TCBManajer_tcbPlayer[1]->obj->x = TCBManajer_PlayerXPos[1];
  }
  const char *btn = getenv("TCB_BTN"); int st = getenv("TCB_BTN_START") ? atoi(getenv("TCB_BTN_START")) : 60;
  if (btn && bf >= st && ((bf - st) % 90) < (strpbrk(btn, "2468") ? 40 : 4)) { for (const char *c = btn; *c; c++) g_pad |= btn_bit(*c); }
  { const char *sa = getenv("TCB_SHOT_AT"); extern void tcb_shot_now(void); if (sa) { char tok[16]; snprintf(tok, sizeof tok, ",%d,", bf); char *hay = (char *)malloc(strlen(sa) + 3); sprintf(hay, ",%s,", sa); if (strstr(hay, tok)) tcb_shot_now(); free(hay); } }
  log_state(frame);
}
#endif
