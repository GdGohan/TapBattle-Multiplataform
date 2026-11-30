/* Plataforma "host" (Linux/macOS/Windows c/ pthread): usada nos testes. No PSP use platform_psp.c. */
#ifndef __PSP__
#define _POSIX_C_SOURCE 200809L
#include "android_psp.h"
#include <time.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdlib.h>
#include <errno.h>

void ap_plat_log(int level, const char *tag, const char *msg) {
  fprintf(stderr, "[%c/%s] %s\n", level == LOG_ERROR ? 'E' : level == LOG_WARN ? 'W' : 'I', tag, msg);
}
/* PC: mouse = toque. HOST_NO_TOUCH=1 simula o PSP (cursor do controle sempre visivel). */
bool ap_plat_has_touch(void) { const char *e = getenv("HOST_NO_TOUCH"); return !(e && *e && *e != '0'); }
int64_t ap_plat_ticks_ms(void) {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}
int64_t ap_plat_free_memory(void) { return 64ll << 20; }
void ap_plat_exit(void) { exit(0); }
void ap_plat_sleep_ms(int ms) { struct timespec t = { ms / 1000, (long)(ms % 1000) * 1000000L }; nanosleep(&t, NULL); }
static pthread_mutex_t g_mx;
static pthread_once_t g_once = PTHREAD_ONCE_INIT;
static void mx_init(void) {
  pthread_mutexattr_t a; pthread_mutexattr_init(&a); pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
  pthread_mutex_init(&g_mx, &a);
}
void ap_plat_lock(void)   { pthread_once(&g_once, mx_init); pthread_mutex_lock(&g_mx); }
void ap_plat_unlock(void) { pthread_mutex_unlock(&g_mx); }
static pthread_mutex_t g_amx;
static pthread_once_t g_aonce = PTHREAD_ONCE_INIT;
static void amx_init(void) {
  pthread_mutexattr_t a; pthread_mutexattr_init(&a); pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
  pthread_mutex_init(&g_amx, &a);
}
void ap_plat_audio_lock(void)   { pthread_once(&g_aonce, amx_init); pthread_mutex_lock(&g_amx); }
void ap_plat_audio_unlock(void) { pthread_mutex_unlock(&g_amx); }
typedef struct { void (*fn)(void *); void *arg; } HThr;
static void *hthr_main(void *p) { HThr h = *(HThr *)p; free(p); h.fn(h.arg); return NULL; }
ApThread ap_plat_thread_start(void (*fn)(void *), void *arg, int stack) {
  (void)stack; pthread_t *t = malloc(sizeof *t); HThr *h = malloc(sizeof *h); if (!t || !h) { free(t); free(h); return NULL; }
  h->fn = fn; h->arg = arg; if (pthread_create(t, NULL, hthr_main, h)) { free(t); free(h); return NULL; } return t;
}
void ap_plat_thread_join(ApThread t) { if (!t) return; pthread_join(*(pthread_t *)t, NULL); free(t); }
uintptr_t ap_plat_thread_id(void) { return (uintptr_t)pthread_self(); }
ApSem ap_plat_sem_create(int n) { sem_t *s = malloc(sizeof *s); if (s) sem_init(s, 0, (unsigned)n); return s; }
bool ap_plat_sem_wait(ApSem sv, int ms) {
  sem_t *s = sv; if (ms < 0) { while (sem_wait(s) && errno == EINTR) {} return true; }
  struct timespec ts; clock_gettime(CLOCK_REALTIME, &ts); ts.tv_sec += ms / 1000; ts.tv_nsec += (long)(ms % 1000) * 1000000L;
  if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
  int r; while ((r = sem_timedwait(s, &ts)) && errno == EINTR) {} return r == 0;
}
void ap_plat_sem_post(ApSem s) { sem_post(s); }
void ap_plat_sem_destroy(ApSem s) { if (s) { sem_destroy(s); free(s); } }
static char g_osk[256]; static bool g_osk_set;
void ap_plat_osk_test_text(const char *t) { if (t) { snprintf(g_osk, sizeof g_osk, "%s", t); g_osk_set = true; } else g_osk_set = false; }
bool ap_plat_osk(const char *title, const char *initial, char *out, size_t n, bool numeric) {
  (void)title; (void)initial; (void)numeric; if (!g_osk_set) return false; snprintf(out, n, "%s", g_osk); return true;
}
/* Entrada por script (so no host): HOST_PAD="60-62:CROSS;100-140:RIGHT+CROSS;200-210:START" (intervalos de quadros, inclusivos).
 * Botoes: CROSS CIRCLE SQUARE TRIANGLE START SELECT UP DOWN LEFT RIGHT L R. Analogico: LX0/LX255/LY0/LY255. */
#include <string.h>
typedef struct { int a, b; uint32_t btn; int lx, ly; } PadStep;
static PadStep g_steps[256]; static int g_nsteps = -1, g_hostFrame;
static void pad_parse(void) {
  g_nsteps = 0; const char *e = getenv("HOST_PAD"); if (!e) return;
  static const struct { const char *n; uint32_t b; } N[] = { {"CROSS", AP_PAD_CROSS}, {"CIRCLE", AP_PAD_CIRCLE}, {"SQUARE", AP_PAD_SQUARE}, {"TRIANGLE", AP_PAD_TRIANGLE},
    {"START", AP_PAD_START}, {"SELECT", AP_PAD_SELECT}, {"UP", AP_PAD_UP}, {"DOWN", AP_PAD_DOWN}, {"LEFT", AP_PAD_LEFT}, {"RIGHT", AP_PAD_RIGHT}, {"L", AP_PAD_L}, {"R", AP_PAD_R} };
  char buf[4096]; snprintf(buf, sizeof buf, "%s", e); char *save1 = NULL;
  for (char *st = strtok_r(buf, ";", &save1); st && g_nsteps < 256; st = strtok_r(NULL, ";", &save1)) {
    PadStep *p = &g_steps[g_nsteps]; memset(p, 0, sizeof *p); p->lx = p->ly = 128;
    char *colon = strchr(st, ':'); if (!colon) continue; *colon = 0;
    int a = 0, b = 0; if (sscanf(st, "%d-%d", &a, &b) < 2) { b = a = atoi(st); } p->a = a; p->b = b;
    char *save2 = NULL;
    for (char *t = strtok_r(colon + 1, "+", &save2); t; t = strtok_r(NULL, "+", &save2)) {
      if (!strncmp(t, "LX", 2)) { p->lx = atoi(t + 2); continue; } if (!strncmp(t, "LY", 2)) { p->ly = atoi(t + 2); continue; }
      for (size_t i = 0; i < sizeof N / sizeof *N; i++) if (!strcmp(t, N[i].n)) p->btn |= N[i].b;
    }
    g_nsteps++;
  }
}
volatile uint32_t g_hostPadExtra;                      /* teclado/controle da janela (Windows, SDL2) */
volatile uint8_t g_hostPadLX = 128, g_hostPadLY = 128;  /* analogico (SDL2): 0..255, centro 128 */
int Input_poll(InputDispatcher *d) {
  if (g_nsteps < 0) pad_parse();
  ApPadState s = {0, g_hostPadLX, g_hostPadLY}; s.buttons |= g_hostPadExtra;
  for (int i = 0; i < g_nsteps; i++) if (g_hostFrame >= g_steps[i].a && g_hostFrame <= g_steps[i].b) { s.buttons |= g_steps[i].btn; if (g_steps[i].lx != 128) s.lx = (uint8_t)g_steps[i].lx; if (g_steps[i].ly != 128) s.ly = (uint8_t)g_steps[i].ly; }
  g_hostFrame++;
  return Input_dispatch(d, &s);
}
bool AndroidPSP_init(void) { return true; }
void AndroidPSP_shutdown(void) {}
bool Audio_init(void) { return true; }
void Audio_shutdown(void) {}
#endif
