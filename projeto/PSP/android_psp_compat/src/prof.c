/* prof.c — implementacao do profiler (ver include/ap_prof.h). */
#include "ap_prof.h"
#ifndef AP_PROF_OFF
#include <string.h>
#include "android_psp.h"
#include "j2c_memory.h"
#ifdef __PSP__
#include <pspkernel.h>
#elif defined(_WIN32)
#include <windows.h>
#elif defined(__dreamcast__) || defined(__DREAMCAST__) || defined(_arch_dreamcast)
#include <arch/timer.h>
#else
#include <time.h>
#endif
#ifndef AP_PROF_PERIOD
#define AP_PROF_PERIOD 120
#endif
int ap_prof_ntex;
uint64_t ap_prof_t0[PROF_N], ap_prof_acc[PROF_N], ap_prof_max[PROF_N];
uint64_t ap_prof_now_us(void) {
#ifdef __PSP__
  return sceKernelGetSystemTimeWide();
#elif defined(_WIN32)
  static LARGE_INTEGER f; LARGE_INTEGER c; if (!f.QuadPart) QueryPerformanceFrequency(&f); QueryPerformanceCounter(&c);
  return (uint64_t)(c.QuadPart * 1000000ull / f.QuadPart);
#elif defined(__dreamcast__) || defined(__DREAMCAST__) || defined(_arch_dreamcast)
  return timer_us_gettime64();   /* KOS: evita clock_gettime (struct timespec incompativel) */
#else
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return (uint64_t)ts.tv_sec * 1000000ull + (uint64_t)ts.tv_nsec / 1000;
#endif
}
static uint64_t g_mdUs[1200]; static int g_mdCalls[1200];
void ap_prof_md(int md, uint64_t us) { if (md >= 0 && md < 1200) { g_mdUs[md] += us; g_mdCalls[md]++; } }
static char g_md[96] = "-"; static int g_frames; static uint64_t g_wall0, g_frameMax, g_frameLast;
static J2CMemStats g_snap; static size_t g_peakSeen;
void ap_prof_note_state(const char *s) { strncpy(g_md, s, sizeof g_md - 1); g_md[sizeof g_md - 1] = 0; }
void ap_prof_frame(void) {
  uint64_t now = ap_prof_now_us();
  if (!g_wall0) { g_wall0 = now; g_frameLast = now; J2C_mem_get_stats(&g_snap); return; }
  uint64_t fd = now - g_frameLast; g_frameLast = now; if (fd > g_frameMax) g_frameMax = fd;
  if (++g_frames < AP_PROF_PERIOD) return;
  J2CMemStats m; J2C_mem_get_stats(&m);
  double wall = (double)(now - g_wall0) / 1000.0, n = (double)g_frames;
  long fa = (long)((m.total_allocations - g_snap.total_allocations) / g_frames), ff = (long)((m.total_frees - g_snap.total_frees) / g_frames);
  long fb = (long)((m.total_bytes - g_snap.total_bytes) / g_frames);
  long freeMax = 0, freeTot = 0;
#ifdef __PSP__
  freeMax = (long)(sceKernelMaxFreeMemSize() >> 10); freeTot = (long)(sceKernelTotalFreeMemSize() >> 10);
#endif
  Log_ef("prof", "md=%s fps=%.1f frame=%.2fms(max %.1f) input=%.2f looper=%.2f anim=%.2f run=%.2f(max %.1f) ondraw=%.2f glend=%.2f draw=%.2f tex=%.2f(n=%d) drawfn=%.2f exec=%.2f g2d=%.2f osb=%.2f sort=%.2f nmback=%.2f nminl=%.2f nmdraw=%.2f spr=%.2f news=%.2f wb=%.2f weather=%.2f shadow=%.2f | alloc/f=%ld free/f=%ld B/f=%ld live=%lu heap=%luKB pico=%luKB livre=%ld/%ldKB",
    g_md, n * 1000.0 / wall, wall / n, g_frameMax / 1000.0, ap_prof_acc[PROF_INPUT] / 1000.0 / n, ap_prof_acc[PROF_LOOPER] / 1000.0 / n, ap_prof_acc[PROF_ANIM] / 1000.0 / n,
    ap_prof_acc[PROF_RUN] / 1000.0 / n, ap_prof_max[PROF_RUN] / 1000.0, ap_prof_acc[PROF_ONDRAW] / 1000.0 / n, ap_prof_acc[PROF_GLEND] / 1000.0 / n, ap_prof_acc[PROF_GPU] / 1000.0 / n, ap_prof_acc[PROF_TEX] / 1000.0 / n, ap_prof_ntex, ap_prof_acc[PROF_DRAWFN] / 1000.0 / n, ap_prof_acc[PROF_DRAWEXEC] / 1000.0 / n, ap_prof_acc[PROF_G2D] / 1000.0 / n, ap_prof_acc[PROF_OSB] / 1000.0 / n, ap_prof_acc[PROF_SORT] / 1000.0 / n, ap_prof_acc[PROF_NMBACK] / 1000.0 / n, ap_prof_acc[PROF_NMINL] / 1000.0 / n, ap_prof_acc[PROF_NMDRAW] / 1000.0 / n, ap_prof_acc[PROF_SPR] / 1000.0 / n, ap_prof_acc[PROF_NEWS] / 1000.0 / n, ap_prof_acc[PROF_WB] / 1000.0 / n, ap_prof_acc[PROF_WEATHER] / 1000.0 / n, ap_prof_acc[PROF_SHADOW] / 1000.0 / n,
    fa, ff, fb, (unsigned long)m.live_blocks, (unsigned long)(m.current_bytes >> 10), (unsigned long)(m.peak_bytes >> 10), freeMax, freeTot);
#ifdef TCB_MEMTRACE
  { extern void J2C_mem_trace_dump(void); J2C_mem_trace_dump(); }   /* quem cresceu desde o ultimo periodo (vazamento) */
#endif
  { int top[3] = { -1, -1, -1 };
    for (int i = 0; i < 1200; i++) { if (!g_mdUs[i]) continue; for (int j = 0; j < 3; j++) if (top[j] < 0 || g_mdUs[i] > g_mdUs[top[j]]) { for (int k = 2; k > j; k--) top[k] = top[k - 1]; top[j] = i; break; } }
    Log_ef("prof", "top estados (ms/quadro, chamadas/quadro): %d=%.2f(x%.1f) %d=%.2f(x%.1f) %d=%.2f(x%.1f)",
      top[0], top[0] >= 0 ? g_mdUs[top[0]] / 1000.0 / n : 0, top[0] >= 0 ? g_mdCalls[top[0]] / n : 0,
      top[1], top[1] >= 0 ? g_mdUs[top[1]] / 1000.0 / n : 0, top[1] >= 0 ? g_mdCalls[top[1]] / n : 0,
      top[2], top[2] >= 0 ? g_mdUs[top[2]] / 1000.0 / n : 0, top[2] >= 0 ? g_mdCalls[top[2]] / n : 0);
    memset(g_mdUs, 0, sizeof g_mdUs); memset(g_mdCalls, 0, sizeof g_mdCalls); }
  (void)g_peakSeen; g_snap = m; g_wall0 = now; g_frames = 0; g_frameMax = 0;
  ap_prof_ntex = 0; memset(ap_prof_acc, 0, sizeof ap_prof_acc); memset(ap_prof_max, 0, sizeof ap_prof_max);
}
#endif

#ifndef AP_PROF_OFF
#include "j2c_all.h"
/* Lista os md das primeiras tarefas ativas (ex.: "676,264"). Chamar uma vez por quadro, antes de ap_prof_frame(). */
void ap_prof_scan_tasks(void) {
  char b[96]; int k = 0; b[0] = 0; int n = 0;
  for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t && n < 6; t = t->next, n++) k += snprintf(b + k, sizeof b - k, "%s%d", n ? "," : "", (int)t->md);
  if (k < (int)sizeof b - 12) snprintf(b + k, sizeof b - k, " gif=%d", Utility_GIFtex ? (int)Utility_GIFtex->n : 0);
  ap_prof_note_state(b);
}
#endif
