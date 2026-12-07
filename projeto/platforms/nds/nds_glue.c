/* nds_glue.c - so libnds (nao inclui os cabecalhos do jogo: os tipos do android_psp_compat conflitam com o videoGL/calico). */
#include <nds.h>
#include <fat.h>
#include <filesystem.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include "nds_glue.h"

static uint16_t *g_vram;
void nds_video_init(void) {
  videoSetMode(MODE_5_2D);
  vramSetBankA(VRAM_A_MAIN_BG);
  int bg = bgInit(3, BgType_Bmp16, BgSize_B16_256x256, 0, 0);
  g_vram = (uint16_t *)bgGetGfxPtr(bg);
  videoSetModeSub(MODE_0_2D);
  consoleDemoInit();                                         /* tela de baixo: texto de diagnostico */
}
/* NitroFS (dados dentro da ROM). No melonDS em modo DSi o nitroFSInit trava (leitura do cartucho); so e tentado fora do DSi. */
bool nds_nitro_init(void) {
  if (isDSiMode()) return false;
  if (!nitroFSInit(NULL)) return false;
  FILE *f = fopen("nitro:/assets/gamedata.pac", "rb");
  if (!f) return false;
  fclose(f); return true;
}
/* Cartao SD do DSi (montado como sd:): true se sd:/TapBattle/assets/gamedata.pac existe. */
bool nds_fat_has_data(void) {
  FILE *f = fopen("sd:/TapBattle/assets/gamedata.pac", "rb");
  if (!f) return false;
  fclose(f); return true;
}
bool nds_fat_init(void) { bool r = fatInitDefault(); iprintf("fatInitDefault=%d\n", (int)r); return r; }
void nds_print(const char *s) { iprintf("%s", s); }
int  nds_running(void) { return pmMainLoop(); }
void nds_vblank(void) { swiWaitForVBlank(); }

/* fb: ABGR8888 (R no byte baixo), sw x sh (256x144) -> RGB555 centralizado na tela de 256x192 (sem escala) */
void nds_present(const uint32_t *fb, int sw, int sh) {
  if (!fb || !g_vram) return;
  int oy = (192 - sh) / 2; if (oy < 0) oy = 0;
  int w = sw < 256 ? sw : 256, h = sh < 192 ? sh : 192;
  for (int y = 0; y < h; y++) {
    const uint32_t *row = fb + (size_t)y * sw; uint16_t *dst = g_vram + (y + oy) * 256;
    for (int x = 0; x < w; x++) {
      uint32_t c = row[x];
      dst[x] = (uint16_t)(ARGB16(1, (c & 0xFF) >> 3, ((c >> 8) & 0xFF) >> 3, ((c >> 16) & 0xFF) >> 3));
    }
  }
}
/* bits: 1 cima 2 baixo 4 esq 8 dir 16 A 32 B 64 X 128 Y 256 L 512 R 1024 start 2048 select */
unsigned nds_keys(int *touchState, int *tx, int *ty) {
  scanKeys();
  uint32_t k = keysHeld(); unsigned m = 0;
  if (k & KEY_UP) m |= 1; if (k & KEY_DOWN) m |= 2; if (k & KEY_LEFT) m |= 4; if (k & KEY_RIGHT) m |= 8;
  if (k & KEY_A) m |= 16; if (k & KEY_B) m |= 32; if (k & KEY_X) m |= 64; if (k & KEY_Y) m |= 128;
  if (k & KEY_L) m |= 256; if (k & KEY_R) m |= 512; if (k & KEY_START) m |= 1024; if (k & KEY_SELECT) m |= 2048;
  *touchState = 0;
  if (keysDown() & KEY_TOUCH) *touchState = 1; else if (keysHeld() & KEY_TOUCH) *touchState = 2; else if (keysUp() & KEY_TOUCH) *touchState = 3;
  if (*touchState == 1 || *touchState == 2) { touchPosition t; touchRead(&t); *tx = t.px; *ty = t.py; }
  return m;
}

/* diagnostico: soma de blocos de 64 KB que o malloc entrega (KB) e maior bloco unico (KB); libera tudo em seguida */
extern char *fake_heap_start, *fake_heap_end;
unsigned nds_heap_start(void) { return (unsigned)fake_heap_start; }
unsigned nds_heap_end(void) { return (unsigned)fake_heap_end; }
unsigned nds_last_ptr, nds_first_ptr;
int nds_probe_heap(int *largestKB) {
  void *head = NULL; int n = 0;
  for (;;) { void **p = (void **)malloc(64 * 1024); if (!p) break; if (!n) nds_first_ptr = (unsigned)p; nds_last_ptr = (unsigned)p; *p = head; head = p; n++; }
  while (head) { void *nx = *(void **)head; free(head); head = nx; }
  int lo = 0, hi = 15 * 1024;
  while (lo < hi) { int mid = (lo + hi + 1) / 2; void *p = malloc((size_t)mid * 1024); if (p) { free(p); lo = mid; } else hi = mid - 1; }
  if (largestKB) *largestKB = lo;
  return n * 64;
}
int nds_probe_fat(void) {
  const char *c[] = { "fat:/", "sd:/", "fat:/TapBattle", "sd:/TapBattle", "sd:/TapBattle/assets/gamedata.pac" };
  for (int i = 0; i < 5; i++) { FILE *f = fopen(c[i], "rb"); iprintf("%s=%d\n", c[i], f != NULL); if (f) fclose(f); }
  return 0;
}

/* --wrap=malloc/realloc/calloc: guarda as alocacoes grandes (>= 64 KB) e o endereco do chamador, para achar onde vai o heap (nds_main as descarrega no log) */
#define BIGN 160
unsigned nds_big_sz[BIGN], nds_big_lr[BIGN]; int nds_big_n;
void *__real_malloc(size_t n); void *__real_realloc(void *p, size_t n); void *__real_calloc(size_t a, size_t b);
static void note(size_t n, unsigned lr) { if (n >= 64 * 1024 && nds_big_n < BIGN) { nds_big_sz[nds_big_n] = (unsigned)n; nds_big_lr[nds_big_n++] = lr; } }
void *__wrap_malloc(size_t n) { note(n, (unsigned)__builtin_return_address(0)); return __real_malloc(n); }
void *__wrap_realloc(void *p, size_t n) { note(n, (unsigned)__builtin_return_address(0)); return __real_realloc(p, n); }
void *__wrap_calloc(size_t a, size_t b) { note(a * b, (unsigned)__builtin_return_address(0)); return __real_calloc(a, b); }

/* relogio e espera (o clock_gettime/nanosleep do newlib nao servem no calico) */
/* O contador de ticks do calico so avanca enquanto ha uma tarefa de tick agendada (no log: 0 ms em todos os quadros).
 * Uma tarefa periodica de 1 s mantem o temporizador rodando. */
static TickTask g_keepTick; static void keep_tick(TickTask *t) { (void)t; }
static int g_tickOn;
unsigned nds_ms_now(void) {
  if (!g_tickOn) { g_tickOn = 1; tickTaskStart(&g_keepTick, keep_tick, ticksFromHz(1), ticksFromHz(1)); }
  return (unsigned)(((unsigned long long)tickGetCount() * 1000ull) / TICK_FREQ); }
void nds_sleep_ms(int ms) { int n = (ms + 15) / 16; if (n < 1) n = 1; while (n-- > 0) swiWaitForVBlank(); }

/* audio: o ARM7 do calico toca um buffer PCM16 mono circular (canal 0, modo Repeat); o ARM9 mistura em software (Audio_render, estereo) e
 * preenche a frente do buffer conforme o tempo (tickGetCount) avanca. Sem maxmod. */
#define ARING 4096
static short g_ring[ARING] __attribute__((aligned(32)));
static void (*g_fill)(short *dst, int frames);
static int g_arate; static unsigned long long g_at0, g_written;
void nds_audio_init(int rate, void (*fill)(short *dst, int frames)) {
  g_fill = fill; g_arate = rate;
  soundInit(); soundPowerOn(); soundSetMixerVolume(127);
  for (int i = 0; i < ARING; i++) g_ring[i] = 0;
  DC_FlushRange(g_ring, sizeof g_ring);
  g_at0 = tickGetCount(); g_written = 0;
  soundPreparePcm(0 | SOUND_START, 2047, 64, soundTimerFromHz(rate), SoundMode_Repeat, SoundFmt_Pcm16, g_ring, 0, ARING / 2);
}
void nds_audio_update(void) {
  if (!g_fill) return;
  unsigned long long el = (unsigned long long)(tickGetCount() - g_at0) * (unsigned)g_arate / TICK_FREQ;     /* amostras tocadas */
  if (g_written < el + 256) g_written = el + 512;                                                          /* atrasou: ressincroniza */
  short tmp[512];
  for (int guard = 0; guard < 3 && g_written < el + ARING * 3 / 4; guard++) {   /* no maximo 3 blocos por quadro: a CPU do DS nao pode travar no audio */
    int n = 256;
    g_fill(tmp, n);
    for (int i = 0; i < n; i++) g_ring[(g_written + i) % ARING] = (short)(((int)tmp[i * 2] + tmp[i * 2 + 1]) >> 1);
    g_written += n;
  }
  DC_FlushRange(g_ring, sizeof g_ring);
}
