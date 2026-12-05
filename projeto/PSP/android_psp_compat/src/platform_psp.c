/* Plataforma PSP (PSPSDK): log, relogio, mutex, entrada (sceCtrl), thread de audio. So compila com psp-gcc. */
#ifdef __PSP__
#include "android_psp.h"
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspaudio.h>
#include <psprtc.h>
#include <malloc.h>
#include <string.h>
#include <pspgu.h>
#include <psppower.h>
#include <stdio.h>
#include <stdlib.h>
#include "gles_backend.h"

#ifndef PSP_MUTEX_ATTR_ALLOW_RECURSIVE
#define PSP_MUTEX_ATTR_ALLOW_RECURSIVE 0x0200
#endif

/* Log em buffer: antes cada mensagem fazia fopen/fclose no Memory Stick (lentissimo, principal suspeito de queda de fps).
 * Agora acumula em RAM e grava em lote (buffer cheio, a cada ~500 ms pelo laco principal, e ao sair). */
#define LOGBUF_SZ 16384
static char g_logbuf[LOGBUF_SZ]; static int g_logn; static uint64_t g_logLastFlush;
/* A gravacao no Memory Stick acontece FORA do mutex global: o buffer e copiado sob a trava e
 * gravado depois. Antes o fopen/fwrite/fclose segurava o mutex que o mixer tambem usava e a thread
 * de audio perdia o prazo (estalos/chiado a cada ~500 ms). */
static char g_logout[LOGBUF_SZ];
static SceLwMutexWorkarea g_logio; static int g_logio_ok;
/* Pasta do jogo (assets/, font.ttf, log.txt...). Padrao ms0:/PSP/GAME/TCB; game_main.c troca pela pasta do EBOOT
 * (argv[0]) quando ela tem assets/ (outra pasta em GAME/, ou "umd0:" quando o PPSSPP abre um EBOOT fora do memstick). */
static char g_root[256] = "ms0:/PSP/GAME/TCB";
const char *ap_plat_game_root(void) { return g_root; }
void ap_plat_set_game_root(const char *dir) { if (dir && *dir) snprintf(g_root, sizeof g_root, "%s", dir); }
static void log_write_out(const char *buf, int n) {
  if (n <= 0) return;
  char path[300]; snprintf(path, sizeof path, "%s/log.txt", g_root);
  FILE *f = fopen(path, "ab"); if (f) { fwrite(buf, 1, (size_t)n, f); fclose(f); }
}
static void log_flush_locked(void) {        /* so no caminho de buffer cheio (raro): grava sob a trava */
  if (!g_logn) return;
  log_write_out(g_logbuf, g_logn);
  g_logn = 0; g_logLastFlush = sceKernelGetSystemTimeWide();
}
void ap_plat_log_flush(void) {
  if (!g_logio_ok) g_logio_ok = sceKernelCreateLwMutex(&g_logio, "ap_logio", 0, 0, NULL) >= 0;
  if (g_logio_ok) sceKernelLockLwMutex(&g_logio, 1, NULL);          /* serializa so quem grava o arquivo */
  ap_plat_lock(); int n = g_logn; if (n) memcpy(g_logout, g_logbuf, (size_t)n); g_logn = 0; g_logLastFlush = sceKernelGetSystemTimeWide(); ap_plat_unlock();
  log_write_out(g_logout, n);
  if (g_logio_ok) sceKernelUnlockLwMutex(&g_logio, 1);
}
void ap_plat_log_tick(void) { if (g_logn && sceKernelGetSystemTimeWide() - g_logLastFlush > 500000) ap_plat_log_flush(); }
void ap_plat_log(int level, const char *tag, const char *msg) {
  if (!tag) tag = "?"; if (!msg) msg = "(null)";
  if (!strncmp(tag, "Era ", 4) || !strcmp(tag, "write ls") || !strcmp(tag, "tasks")) return;     /* tags ruidosas do Java */
  if (level == LOG_ERROR) printf("[E/%s] %s\n", tag, msg);
  ap_plat_lock();
  int room = LOGBUF_SZ - g_logn;
  int w = snprintf(g_logbuf + g_logn, (size_t)room, "[%d/%s] %s\n", level, tag, msg);
  if (w >= room) { log_flush_locked(); w = snprintf(g_logbuf, LOGBUF_SZ, "[%d/%s] %s\n", level, tag, msg); if (w >= LOGBUF_SZ) w = LOGBUF_SZ - 1; }
  g_logn += w < 0 ? 0 : w;
  ap_plat_unlock();
}
bool ap_plat_has_touch(void) { return false; }

/* Erro fatal antes do jogo comecar (ex.: dados ausentes): grava o log e mostra a mensagem na tela de
 * depuracao do PSPSDK (texto ASCII) ate o jogador apertar START. Melhor que seguir e ler ponteiro nulo.
 * Chamar com o GU desligado (antes de GLES_init ou depois de GLES_shutdown). */
#include <pspdisplay.h>
void ap_plat_fatal(const char *msg) {
  ap_plat_log(LOG_ERROR, "fatal", msg ? msg : "(erro)");
  ap_plat_log_flush();
  pspDebugScreenInit();                     /* quem chama ja desligou o GU (GLES_shutdown) ou ainda nao o ligou */
  pspDebugScreenSetBackColor(0xFF402000); pspDebugScreenSetTextColor(0xFFFFFFFF); pspDebugScreenClear();
  pspDebugScreenPrintf("\n Tap Battle\n\n%s\n\n Pressione START para sair.\n", msg ? msg : "");
  sceCtrlSetSamplingCycle(0); sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
  SceCtrlData pad;
  for (;;) { sceCtrlReadBufferPositive(&pad, 1); if (pad.Buttons & PSP_CTRL_START) break; sceDisplayWaitVblankStart(); }
  sceKernelExitGame();
}
int64_t ap_plat_ticks_ms(void) { return (int64_t)(sceKernelGetSystemTimeWide() / 1000); }
int64_t ap_plat_free_memory(void) { return (int64_t)sceKernelMaxFreeMemSize(); }
int64_t ap_plat_heap_used(void) { return (int64_t)mallinfo().uordblks; }
void ap_plat_exit(void) { sceKernelExitGame(); }
void ap_plat_sleep_ms(int ms) { sceKernelDelayThread((SceUInt)ms * 1000); }
/* PSPSDK expoe mutex como LwMutex (workarea fornecida pelo chamador). */
static SceLwMutexWorkarea g_mx;
static int g_mx_ok = 0;
static void mx_ensure(void) { if (!g_mx_ok) g_mx_ok = sceKernelCreateLwMutex(&g_mx, "ap_mx", PSP_MUTEX_ATTR_ALLOW_RECURSIVE, 0, NULL) >= 0; }
void ap_plat_lock(void)   { mx_ensure(); if (g_mx_ok) sceKernelLockLwMutex(&g_mx, 1, NULL); }
void ap_plat_unlock(void) { if (g_mx_ok) sceKernelUnlockLwMutex(&g_mx, 1); }
/* Trava exclusiva do mixer (ver android_psp.h). */
static SceLwMutexWorkarea g_amx;
static int g_amx_ok = 0;
void ap_plat_audio_lock(void)   { if (!g_amx_ok) g_amx_ok = sceKernelCreateLwMutex(&g_amx, "ap_amx", PSP_MUTEX_ATTR_ALLOW_RECURSIVE, 0, NULL) >= 0; if (g_amx_ok) sceKernelLockLwMutex(&g_amx, 1, NULL); }
void ap_plat_audio_unlock(void) { if (g_amx_ok) sceKernelUnlockLwMutex(&g_amx, 1); }

/* ---- threads e semaforos ---- */
typedef struct { void (*fn)(void *); void *arg; } PThr;
static int pthr_main(SceSize len, void *argp) { PThr t = *(PThr *)argp; (void)len; t.fn(t.arg); sceKernelExitDeleteThread(0); return 0; }   /* sem apagar, a pilha de 64 KB ficava presa e depois de ~25 threads nao dava para criar outra */
ApThread ap_plat_thread_start(void (*fn)(void *), void *arg, int stack) {
  SceUID id = sceKernelCreateThread("ap_thr", pthr_main, 0x20, stack > 0 ? stack : 0x10000, 0, NULL); if (id < 0) return NULL;
  PThr t = { fn, arg }; sceKernelStartThread(id, sizeof t, &t);          /* argp e copiado pelo kernel */
  return (ApThread)(intptr_t)(id + 1);                                   /* +1: NULL = erro */
}
void ap_plat_thread_join(ApThread t) { if (!t) return; SceUID id = (SceUID)((intptr_t)t - 1); sceKernelWaitThreadEnd(id, NULL); sceKernelDeleteThread(id); }
uintptr_t ap_plat_thread_id(void) { return (uintptr_t)sceKernelGetThreadId(); }
ApSem ap_plat_sem_create(int n) { SceUID id = sceKernelCreateSema("ap_sem", 0, n, 0x7FFFFFFF, NULL); return id < 0 ? NULL : (ApSem)(intptr_t)(id + 1); }
bool ap_plat_sem_wait(ApSem s, int ms) {
  SceUID id = (SceUID)((intptr_t)s - 1); SceUInt to = (SceUInt)ms * 1000;
  return sceKernelWaitSema(id, 1, ms < 0 ? NULL : &to) >= 0;
}
void ap_plat_sem_post(ApSem s) { sceKernelSignalSema((SceUID)((intptr_t)s - 1), 1); }
void ap_plat_sem_destroy(ApSem s) { if (s) sceKernelDeleteSema((SceUID)((intptr_t)s - 1)); }

/* ---- botao HOME / saida ---- */
static volatile int g_running = 1;
static int exit_cb(int a, int b, void *c) { (void)a; (void)b; (void)c; g_running = 0; ap_plat_log_flush(); sceKernelExitGame(); return 0; }
static int cb_thread(SceSize args, void *argp) { (void)args; (void)argp; int id = sceKernelCreateCallback("exit_cb", exit_cb, NULL); sceKernelRegisterExitCallback(id); sceKernelSleepThreadCB(); return 0; }

/* ---- entrada ---- */
/* Entrada por script (depuracao no PPSSPP): se existir <pasta do jogo>/pad.txt, le uma linha no formato do host
 * ("560-566:CROSS;640-646:CROSS;800-810:LX200+CROSS") e injeta esses botoes por intervalo de quadros. Sem o arquivo, nada muda. */
typedef struct { int a, b; uint32_t btn; int lx, ly; } PadStep;
static PadStep g_steps[128]; static int g_nsteps = -1, g_padFrame;
static void pad_parse(void) {
  g_nsteps = 0; static char buf[2048]; char path[300]; snprintf(path, sizeof path, "%s/pad.txt", g_root); FILE *f = fopen(path, "r"); if (!f) return;
  size_t n = fread(buf, 1, sizeof buf - 1, f); fclose(f); buf[n] = 0; for (char *q = buf; *q; q++) if (*q == '\n' || *q == '\r') *q = 0;
  static const struct { const char *n; uint32_t b; } N[] = { {"CROSS", AP_PAD_CROSS}, {"CIRCLE", AP_PAD_CIRCLE}, {"SQUARE", AP_PAD_SQUARE}, {"TRIANGLE", AP_PAD_TRIANGLE},
    {"START", AP_PAD_START}, {"SELECT", AP_PAD_SELECT}, {"UP", AP_PAD_UP}, {"DOWN", AP_PAD_DOWN}, {"LEFT", AP_PAD_LEFT}, {"RIGHT", AP_PAD_RIGHT}, {"L", AP_PAD_L}, {"R", AP_PAD_R} };
  char *s1 = NULL;
  for (char *st = strtok_r(buf, ";", &s1); st && g_nsteps < 128; st = strtok_r(NULL, ";", &s1)) {
    PadStep *p = &g_steps[g_nsteps]; memset(p, 0, sizeof *p); p->lx = p->ly = 128;
    char *c = strchr(st, ':'); if (!c) continue; *c = 0; int a = 0, b = 0; if (sscanf(st, "%d-%d", &a, &b) < 2) { b = a = atoi(st); } p->a = a; p->b = b;
    char *s2 = NULL;
    for (char *t = strtok_r(c + 1, "+", &s2); t; t = strtok_r(NULL, "+", &s2)) {
      if (!strncmp(t, "LX", 2)) { p->lx = atoi(t + 2); continue; } if (!strncmp(t, "LY", 2)) { p->ly = atoi(t + 2); continue; }
      for (unsigned i = 0; i < sizeof N / sizeof *N; i++) if (!strcmp(t, N[i].n)) p->btn |= N[i].b;
    }
    g_nsteps++;
  }
}
int Input_poll(InputDispatcher *d) {
  SceCtrlData pad; sceCtrlPeekBufferPositive(&pad, 1);
  ApPadState s = { 0, pad.Lx, pad.Ly };
  static const struct { unsigned psp; uint32_t ap; } m[] = {
    { PSP_CTRL_SELECT, AP_PAD_SELECT }, { PSP_CTRL_START, AP_PAD_START }, { PSP_CTRL_UP, AP_PAD_UP }, { PSP_CTRL_RIGHT, AP_PAD_RIGHT },
    { PSP_CTRL_DOWN, AP_PAD_DOWN }, { PSP_CTRL_LEFT, AP_PAD_LEFT }, { PSP_CTRL_LTRIGGER, AP_PAD_L }, { PSP_CTRL_RTRIGGER, AP_PAD_R },
    { PSP_CTRL_TRIANGLE, AP_PAD_TRIANGLE }, { PSP_CTRL_CIRCLE, AP_PAD_CIRCLE }, { PSP_CTRL_CROSS, AP_PAD_CROSS }, { PSP_CTRL_SQUARE, AP_PAD_SQUARE } };
  for (unsigned i = 0; i < sizeof m / sizeof *m; i++) if (pad.Buttons & m[i].psp) s.buttons |= m[i].ap;
  if (g_nsteps < 0) pad_parse();
  for (int i = 0; i < g_nsteps; i++) if (g_padFrame >= g_steps[i].a && g_padFrame <= g_steps[i].b) { s.buttons |= g_steps[i].btn; if (g_steps[i].lx != 128) s.lx = (uint8_t)g_steps[i].lx; if (g_steps[i].ly != 128) s.ly = (uint8_t)g_steps[i].ly; }
  g_padFrame++;
  return Input_dispatch(d, &s);
}

/* ---- audio: thread de saida (so mistura) + thread de decodificacao ----
 * Saida: 3 buffers em rodizio. O hardware le o buffer por DMA depois que sceAudioOutputPannedBlocking
 * retorna; reescrever o mesmo buffer (como antes) corrompia o que ainda estava tocando no PSP real.
 * Prioridades (menor numero = mais prioritaria): saida 0x12 > decodificacao 0x16 > jogo 0x20. */
#define AUDIO_FRAMES 1024
#define AUDIO_NBUF 3
static int g_ach = -1; static volatile int g_audio_on; static SceUID g_athread = -1, g_dthread = -1;
static int16_t g_abuf[AUDIO_NBUF][AUDIO_FRAMES * 2] __attribute__((aligned(64)));
static int audio_thread(SceSize a, void *p) {
  (void)a; (void)p; int cur = 0;
  while (g_audio_on) {
    Audio_render(g_abuf[cur], AUDIO_FRAMES);
    sceAudioOutputPannedBlocking(g_ach, PSP_AUDIO_VOLUME_MAX, PSP_AUDIO_VOLUME_MAX, g_abuf[cur]);
    cur = (cur + 1) % AUDIO_NBUF;
  }
  return 0;
}
static int decode_thread(SceSize a, void *p) { (void)a; (void)p; Audio_decodeThreadLoop(&g_audio_on); return 0; }
bool Audio_init(void) {
  if (g_ach >= 0) return true;
  g_ach = sceAudioChReserve(PSP_AUDIO_NEXT_CHANNEL, AUDIO_FRAMES, PSP_AUDIO_FORMAT_STEREO); if (g_ach < 0) return false;
  g_audio_on = 1;
  /* A decodificacao (stb_vorbis usa alloca) fica com a pilha grande; a saida so mistura. */
  g_dthread = sceKernelCreateThread("ap_adec", decode_thread, 0x16, 0x40000, 0, NULL);
  if (g_dthread >= 0) sceKernelStartThread(g_dthread, 0, NULL);
  g_athread = sceKernelCreateThread("ap_audio", audio_thread, 0x12, 0x10000, 0, NULL);
  if (g_athread < 0) return false; sceKernelStartThread(g_athread, 0, NULL); return true;
}
void Audio_shutdown(void) {
  g_audio_on = 0;
  if (g_athread >= 0) { sceKernelWaitThreadEnd(g_athread, NULL); sceKernelDeleteThread(g_athread); g_athread = -1; }
  if (g_dthread >= 0) { sceKernelWaitThreadEnd(g_dthread, NULL); sceKernelDeleteThread(g_dthread); g_dthread = -1; }
  if (g_ach >= 0) { sceAudioChRelease(g_ach); g_ach = -1; }
}

/* A pilha TCP fica em um objeto separado para manter seus import stubs
 * contíguos no ELF; isso é necessário para o psp-fixup-imports. */
extern bool psp_net_init(void);
extern void psp_net_shutdown(void);
bool AndroidPSP_init(void) {
  SceUID t = sceKernelCreateThread("cb", cb_thread, 0x11, 0xFA0, 0, NULL); if (t >= 0) sceKernelStartThread(t, 0, NULL);
  scePowerSetClockFrequency(333, 333, 166);                 /* o padrao e 222 MHz */
  sceCtrlSetSamplingCycle(0); sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
  psp_net_init();
  return Audio_init();
}
void AndroidPSP_shutdown(void) { Audio_shutdown(); psp_net_shutdown(); }
#endif
