#include <stdio.h>
<<<<<<< HEAD
=======
#include <stdlib.h>
>>>>>>> deec5fe (commit)
#include <string.h>
#include "android_psp.h"
#include "j2c_all.h"
#include <SDL.h>
#include "game_boot.h"
#include "gles_backend.h"
#include "gles_soft.h"

/* libctru (ctr_hw.c) define nomes que o jogo tambem define (Thread, Result...): os dois mundos ficam em arquivos separados e so trocam inteiros. */
enum { HW_A = 1, HW_B = 2, HW_X = 4, HW_Y = 8, HW_UP = 16, HW_DOWN = 32, HW_LEFT = 64, HW_RIGHT = 128, HW_L = 256, HW_R = 512, HW_START = 1024, HW_SELECT = 2048 };
void ctr_hw_init(void);
int ctr_hw_running(void);
unsigned ctr_hw_poll(int *lx, int *ly, int *touching, int *tx, int *ty);
void ctr_hw_fail_wait(void);
void ctr_hw_exit(void);

extern volatile uint32_t g_hostPadExtra;
extern volatile uint8_t g_hostPadLX, g_hostPadLY;
extern void gles_c3d_set_bottom(bool on);
extern void Audio_render(int16_t *out, int frames);
static void audio_cb(void *u, Uint8 *s, int len) { (void)u; Audio_render((int16_t *)s, len / 4); }

<<<<<<< HEAD
int main(int argc, char **argv) {
  (void)argc; (void)argv;
=======
static void poll_input(bool menu) {
  static bool down; static float x, y;
  int lx, ly, touching, tx, ty; unsigned k = ctr_hw_poll(&lx, &ly, &touching, &tx, &ty); uint32_t b = 0;
  if (k & HW_A) b |= AP_PAD_CROSS;  if (k & HW_B) b |= AP_PAD_CIRCLE; if (k & HW_X) b |= AP_PAD_TRIANGLE; if (k & HW_Y) b |= AP_PAD_SQUARE;
  if (k & HW_UP) b |= AP_PAD_UP; if (k & HW_DOWN) b |= AP_PAD_DOWN; if (k & HW_LEFT) b |= AP_PAD_LEFT; if (k & HW_RIGHT) b |= AP_PAD_RIGHT;
  if (k & HW_L) b |= AP_PAD_L; if (k & HW_R) b |= AP_PAD_R; if (k & HW_START) b |= AP_PAD_START; if (k & HW_SELECT) b |= AP_PAD_SELECT;
  g_hostPadExtra = b;
  g_hostPadLX = (uint8_t)(128 + lx * 127 / 160); g_hostPadLY = (uint8_t)(128 - ly * 127 / 160);
  gles_c3d_set_bottom(menu);
  if (menu && touching) {                                /* a tela de baixo (320x240) mostra o quadro 480x272 centralizado com barras */
    float s = 320.f / 480.f, oy = (240.f - 272.f * s) * 0.5f; x = tx / s; y = (ty - oy) / s;
    if (y < 0) y = 0; if (y > 271) y = 271;
    TCB_touch(down ? MotionEvent_ACTION_MOVE : MotionEvent_ACTION_DOWN, x, y); down = true;
  } else if (down) { TCB_touch(MotionEvent_ACTION_UP, x, y); down = false; }   /* na ultima posicao: as listas usam a coordenada do UP */
}
/* Dialogos (menu de modos, chave do torneio...): o jogo espera num laco de Thread_sleep na thread principal; sem isto o 3DS travava ao abri-los. */
static void ui_pump(void) {
  static bool in; if (in || !ExtraModes_pauseGame) return; in = true;
  if (!ctr_hw_running()) { ctr_hw_exit(); exit(0); }
  poll_input(true); TCB_ui_frame(false);
  in = false;
}

int main(int argc, char **argv) {
  (void)argc; (void)argv;
  (void)Thread_isMain();                                 /* fixa esta thread como a principal antes da de audio (ui_pump depende disso) */
>>>>>>> deec5fe (commit)
  ctr_hw_init();
  printf("Tap Battle (GPU)\nCarregando...\n");
  freopen("sdmc:/3ds/TapBattle/log.txt", "w", stderr);
  SDL_Init(SDL_INIT_AUDIO | SDL_INIT_TIMER);
  SDL_AudioSpec want = {0}, have; want.freq = 44100; want.format = AUDIO_S16SYS; want.channels = 2; want.samples = 1024; want.callback = audio_cb;
  SDL_AudioDeviceID dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
  g_gl_backend = gles_backend_c3d();
  if (!g_gl_backend || !TCB_boot("sdmc:/3ds/TapBattle")) {
    printf("Falha ao iniciar (dados em sdmc:/3ds/TapBattle? ver log.txt)\nSTART sai.\n");
    ctr_hw_fail_wait(); ctr_hw_exit(); return 1;
  }
  if (dev) SDL_PauseAudioDevice(dev, 0);
<<<<<<< HEAD
  bool down = false;
  while (ctr_hw_running()) {
    int lx, ly, touching, tx, ty; unsigned k = ctr_hw_poll(&lx, &ly, &touching, &tx, &ty); uint32_t b = 0;
    if (k & HW_A) b |= AP_PAD_CROSS;  if (k & HW_B) b |= AP_PAD_CIRCLE; if (k & HW_X) b |= AP_PAD_TRIANGLE; if (k & HW_Y) b |= AP_PAD_SQUARE;
    if (k & HW_UP) b |= AP_PAD_UP; if (k & HW_DOWN) b |= AP_PAD_DOWN; if (k & HW_LEFT) b |= AP_PAD_LEFT; if (k & HW_RIGHT) b |= AP_PAD_RIGHT;
    if (k & HW_L) b |= AP_PAD_L; if (k & HW_R) b |= AP_PAD_R; if (k & HW_START) b |= AP_PAD_START; if (k & HW_SELECT) b |= AP_PAD_SELECT;
    g_hostPadExtra = b;
    g_hostPadLX = (uint8_t)(128 + lx * 127 / 160); g_hostPadLY = (uint8_t)(128 - ly * 127 / 160);
    bool menu = !TCB_inBattle();
    gles_c3d_set_bottom(menu);
    if (menu && touching) {                                /* a tela de baixo (320x240) mostra o quadro 480x272 centralizado com barras */
      float s = 320.f / 480.f, oy = (240.f - 272.f * s) * 0.5f, x = tx / s, y = (ty - oy) / s;
      if (y < 0) y = 0; if (y > 271) y = 271;
      TCB_touch(down ? MotionEvent_ACTION_MOVE : MotionEvent_ACTION_DOWN, x, y); down = true;
    } else if (down) { TCB_touch(MotionEvent_ACTION_UP, 0, 0); down = false; }
=======
  ap_sleep_hook = ui_pump;
  while (ctr_hw_running()) {
    poll_input(!TCB_inBattle());
>>>>>>> deec5fe (commit)
    TCB_frame(false);
  }
  if (dev) SDL_CloseAudioDevice(dev);
  GLES_shutdown(); ctr_hw_exit();
  return 0;
}
