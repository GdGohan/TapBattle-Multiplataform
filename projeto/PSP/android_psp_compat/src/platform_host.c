/* Plataforma "host" (Linux/macOS/Windows c/ pthread): usada nos testes. No PSP use platform_psp.c. */
#ifndef __PSP__
#if !defined(__DREAMCAST__) && !defined(__dreamcast__) && !defined(_arch_dreamcast)
#define _POSIX_C_SOURCE 200809L
#endif
#include "android_psp.h"
#include <time.h>
#include <pthread.h>
#include <stdlib.h>
#include <errno.h>
/* KOS (kos-cc): define __DREAMCAST__ / _arch_dreamcast, nao __dreamcast__ (que e so o GCC de SH). */
#if defined(__DREAMCAST__) || defined(__dreamcast__) || defined(_arch_dreamcast)
#define AP_DC 1
#endif
#if defined(AP_DC)
#include <arch/timer.h>
#include <kos/thread.h>
#endif

/* Alem do stderr (que o .exe de janela nao mostra), grava log.txt na pasta atual (TCB_LOGFILE troca; TCB_LOGFILE=- desliga).
 * Descarrega a cada erro/aviso, a cada 32 linhas e ao sair. Falha ao abrir (pasta so de leitura, Android) e ignorada. */
static FILE *g_logf; static int g_logInit, g_logN;
static void tcb_log_close(void) { if (g_logf) { fclose(g_logf); g_logf = NULL; } }
void ap_plat_log(int level, const char *tag, const char *msg) {
  if (!g_logInit) {
    g_logInit = 1;
#if !defined(__EMSCRIPTEN__)
    #if defined(TCB_NDS)
    const char *lf = "sd:/TapBattle/log.txt";            /* DSi: o cartao e a unica saida de texto completa (a tela do console corta as linhas) */
#else
    const char *lf = getenv("TCB_LOGFILE"); if (!lf) lf = "log.txt";
#endif
    if (lf[0] != '-') { g_logf = fopen(lf, "w"); if (g_logf) atexit(tcb_log_close); }
#endif
  }
  if (g_logf) {
    fprintf(g_logf, "[%c/%s] %s\n", level == LOG_ERROR ? 'E' : level == LOG_WARN ? 'W' : 'I', tag, msg);
#if defined(TCB_NDS)
    fflush(g_logf);                                   /* DS: sem console de depuracao; o log no cartao e a unica pista de onde parou */
#else
    if (level != LOG_INFO || (++g_logN & 31) == 0) fflush(g_logf);
#endif
  }
  fprintf(stderr, "[%c/%s] %s\n", level == LOG_ERROR ? 'E' : level == LOG_WARN ? 'W' : 'I', tag, msg);
}
#if defined(TCB_NDS)
void ap_plat_log_flush(void) { if (g_logf) fflush(g_logf); }   /* habilita o log do J2C-MEM (weak no j2c_memory.c) */
#endif
/* PC: mouse = toque. HOST_NO_TOUCH=1 simula o PSP (cursor do controle sempre visivel). PS2 e Dreamcast nao tem toque nem mouse. */
#if defined(TCB_PS2) || defined(AP_DC)
bool ap_plat_has_touch(void) { return false; }
#else
bool ap_plat_has_touch(void) { const char *e = getenv("HOST_NO_TOUCH"); return !(e && *e && *e != '0'); }
#endif
#if defined(AP_DC)
/* KOS: evita clock_gettime/nanosleep (prototipos com struct timespec incompativel entre newlib e KOS). */
int64_t ap_plat_ticks_ms(void) { return (int64_t)timer_ms_gettime64(); }
#elif defined(TCB_NDS)
extern unsigned nds_ms_now(void);                       /* nds_glue.c: tickGetCount() do calico, estendido para 64 bits */
int64_t ap_plat_ticks_ms(void) { static uint64_t acc; static unsigned last; unsigned n = nds_ms_now(); acc += (unsigned)(n - last); last = n; return (int64_t)acc; }
#else
int64_t ap_plat_ticks_ms(void) {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}
#endif
#if defined(TCB_NDS)
extern char *fake_heap_end;                              /* calico: fim do heap (DSi ~0x2FF0000) */
int64_t ap_plat_free_memory(void) { extern int64_t ap_plat_heap_used(void); extern char *fake_heap_start; return (int64_t)(fake_heap_end - fake_heap_start) - ap_plat_heap_used(); }
#else
int64_t ap_plat_free_memory(void) { return 64ll << 20; }
#endif
#if defined(__GLIBC__)
#include <malloc.h>
int64_t ap_plat_heap_used(void) { return (int64_t)mallinfo().uordblks; }
#elif defined(_WIN32)
/* Windows: memoria privada do processo (inclui heap do C e texturas); serve para comparar com o heap do PSP. */
#include <windows.h>
#ifndef PSAPI_VERSION
#define PSAPI_VERSION 2          /* GetProcessMemoryInfo -> K32GetProcessMemoryInfo (kernel32, sem -lpsapi) */
#endif
#include <psapi.h>
int64_t ap_plat_heap_used(void) {
  PROCESS_MEMORY_COUNTERS_EX pm; pm.cb = sizeof pm;
  return GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS *)&pm, sizeof pm) ? (int64_t)pm.PrivateUsage : -1;
}
#elif defined(TCB_NDS)
#include <malloc.h>
int64_t ap_plat_heap_used(void) { struct mallinfo mi = mallinfo(); return (int64_t)mi.uordblks; }   /* newlib */
#else
int64_t ap_plat_heap_used(void) { return -1; }   /* macOS/consoles: sem mallinfo portavel */
#endif
void ap_plat_exit(void) { exit(0); }
#if defined(AP_DC)
void ap_plat_sleep_ms(int ms) { thd_sleep(ms > 0 ? ms : 1); }
#elif defined(TCB_NDS)
extern void nds_sleep_ms(int ms);
void ap_plat_sleep_ms(int ms) { nds_sleep_ms(ms); }
#else
void ap_plat_sleep_ms(int ms) { struct timespec t = { ms / 1000, (long)(ms % 1000) * 1000000L }, rest; nanosleep(&t, &rest); }   /* Wii U (wut): com NULL no 2o argumento o nanosleep grava no endereco 0 */
#endif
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
/* Semaforo contador com mutex + variavel de condicao. Nao usa <semaphore.h>: o macOS nao implementa semaforos sem
 * nome (sem_init devolve ENOSYS e sem_timedwait nao existe), e pthread_cond_timedwait existe em todas as plataformas
 * com pthread (Linux, macOS, mingw/winpthreads, Vita, Switch, Emscripten). A espera dorme na condicao (sem consumir
 * CPU); acordadas espurias e EINTR so repetem o laco ate o contador ficar positivo ou o prazo absoluto vencer. */
typedef struct { pthread_mutex_t m; pthread_cond_t c; unsigned n; } HSem;
ApSem ap_plat_sem_create(int n) {
  HSem *s = malloc(sizeof *s); if (!s) return NULL;
  if (pthread_mutex_init(&s->m, NULL)) { free(s); return NULL; }
  if (pthread_cond_init(&s->c, NULL)) { pthread_mutex_destroy(&s->m); free(s); return NULL; }
  s->n = n > 0 ? (unsigned)n : 0; return s;
}
#if defined(AP_DC)
/* KOS: espera por polling de 1 ms (sem struct timespec); prazo medido com timer_ms_gettime64. */
bool ap_plat_sem_wait(ApSem sv, int ms) {
  HSem *s = sv; if (!s) return false;
  uint64_t end = ms >= 0 ? timer_ms_gettime64() + (uint64_t)ms : 0;
  for (;;) {
    pthread_mutex_lock(&s->m);
    if (s->n > 0) { s->n--; pthread_mutex_unlock(&s->m); return true; }
    pthread_mutex_unlock(&s->m);
    if (ms >= 0 && timer_ms_gettime64() >= end) return false;
    thd_sleep(1);
  }
}
#else
bool ap_plat_sem_wait(ApSem sv, int ms) {
  HSem *s = sv; if (!s) return false;
  struct timespec ts;
  if (ms >= 0) {   /* prazo absoluto em CLOCK_REALTIME (relogio padrao de pthread_cond_timedwait) */
    clock_gettime(CLOCK_REALTIME, &ts); ts.tv_sec += ms / 1000; ts.tv_nsec += (long)(ms % 1000) * 1000000L;
    if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
  }
  pthread_mutex_lock(&s->m);
  while (s->n == 0) {
    int r = ms < 0 ? pthread_cond_wait(&s->c, &s->m) : pthread_cond_timedwait(&s->c, &s->m, &ts);
    if (r == ETIMEDOUT) break;
  }
  bool ok = s->n > 0; if (ok) s->n--;
  pthread_mutex_unlock(&s->m);
  return ok;
}
#endif
void ap_plat_sem_post(ApSem sv) {
  HSem *s = sv; if (!s) return;
  pthread_mutex_lock(&s->m); s->n++; pthread_cond_signal(&s->c); pthread_mutex_unlock(&s->m);
}
void ap_plat_sem_destroy(ApSem sv) { HSem *s = sv; if (s) { pthread_cond_destroy(&s->c); pthread_mutex_destroy(&s->m); free(s); } }
static char g_osk[256]; static bool g_osk_set;
void ap_plat_osk_test_text(const char *t) { if (t) { snprintf(g_osk, sizeof g_osk, "%s", t); g_osk_set = true; } else g_osk_set = false; }
bool (*ap_plat_osk_hook)(const char *title, const char *initial, char *out, size_t n, bool numeric);   /* SDL: teclado real (sdl_main.c) */
bool ap_plat_osk(const char *title, const char *initial, char *out, size_t n, bool numeric) {
  if (g_osk_set) { snprintf(out, n, "%s", g_osk); return true; }          /* testes: texto forcado */
  return ap_plat_osk_hook ? ap_plat_osk_hook(title, initial, out, n, numeric) : false;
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
