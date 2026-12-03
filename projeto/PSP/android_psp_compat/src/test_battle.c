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
