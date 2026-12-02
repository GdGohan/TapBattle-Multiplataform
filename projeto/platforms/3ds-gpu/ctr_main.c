/* Nintendo 3DS com GPU (citro3d): ponto de entrada sem o video do SDL (que e so software e disputa as telas com o citro3d).
 * Audio pelo SDL (ndsp); botoes e toque pelo hid. Tela de cima = jogo; tela de baixo = jogo nos menus (toque direto), apagada na partida. */
#include <stdio.h>
#include <string.h>
#include "android_psp.h"
#include "j2c_all.h"
#define Thread CtrThread   /* libctru tambem define "Thread": renomeia so dentro dos cabecalhos dela */
#include <3ds.h>
#include <citro3d.h>
#undef Thread
#include <SDL.h>
#include "game_boot.h"
#include "gles_backend.h"
#include "gles_soft.h"

extern volatile uint32_t g_hostPadExtra;
extern volatile uint8_t g_hostPadLX, g_hostPadLY;
extern void gles_c3d_set_bottom(bool on);
extern void Audio_render(int16_t *out, int frames);
static void audio_cb(void *u, Uint8 *s, int len) { (void)u; Audio_render((int16_t *)s, len / 4); }

int main(int argc, char **argv) {
  (void)argc; (void)argv;
  gfxInitDefault();
  consoleInit(GFX_BOTTOM, NULL); printf("Tap Battle (GPU)\nCarregando...\n");
  osSetSpeedupEnable(true);
  freopen("sdmc:/3ds/TapBattle/log.txt", "w", stderr);
  SDL_Init(SDL_INIT_AUDIO | SDL_INIT_TIMER);
  SDL_AudioSpec want = {0}, have; want.freq = 44100; want.format = AUDIO_S16SYS; want.channels = 2; want.samples = 1024; want.callback = audio_cb;
  SDL_AudioDeviceID dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
  g_gl_backend = gles_backend_c3d();
  if (!g_gl_backend || !TCB_boot("sdmc:/3ds/TapBattle")) {
    printf("Falha ao iniciar (dados em sdmc:/3ds/TapBattle? ver log.txt)\nSTART sai.\n");
    while (aptMainLoop()) { hidScanInput(); if (hidKeysDown() & KEY_START) break; gspWaitForVBlank(); }
    gfxExit(); return 1;
  }
  if (dev) SDL_PauseAudioDevice(dev, 0);
  bool down = false;
  while (aptMainLoop()) {
    hidScanInput();
    u32 k = hidKeysHeld(); uint32_t b = 0;
    if (k & KEY_A) b |= AP_PAD_CROSS;  if (k & KEY_B) b |= AP_PAD_CIRCLE; if (k & KEY_X) b |= AP_PAD_TRIANGLE; if (k & KEY_Y) b |= AP_PAD_SQUARE;
    if (k & KEY_DUP) b |= AP_PAD_UP; if (k & KEY_DDOWN) b |= AP_PAD_DOWN; if (k & KEY_DLEFT) b |= AP_PAD_LEFT; if (k & KEY_DRIGHT) b |= AP_PAD_RIGHT;
    if (k & KEY_L) b |= AP_PAD_L; if (k & KEY_R) b |= AP_PAD_R; if (k & KEY_START) b |= AP_PAD_START; if (k & KEY_SELECT) b |= AP_PAD_SELECT;
    g_hostPadExtra = b;
    circlePosition cp; hidCircleRead(&cp); g_hostPadLX = (uint8_t)(128 + cp.dx * 127 / 160); g_hostPadLY = (uint8_t)(128 - cp.dy * 127 / 160);
    bool menu = !TCB_inBattle();
    gles_c3d_set_bottom(menu);
    touchPosition tp; hidTouchRead(&tp);
    if (menu && (k & KEY_TOUCH)) {                         /* a tela de baixo (320x240) mostra o quadro 480x272 centralizado com barras */
      float s = 320.f / 480.f, oy = (240.f - 272.f * s) * 0.5f, x = tp.px / s, y = (tp.py - oy) / s;
      if (y < 0) y = 0; if (y > 271) y = 271;
      TCB_touch(down ? MotionEvent_ACTION_MOVE : MotionEvent_ACTION_DOWN, x, y); down = true;
    } else if (down) { TCB_touch(MotionEvent_ACTION_UP, 0, 0); down = false; }
    TCB_frame(false);
  }
  if (dev) SDL_CloseAudioDevice(dev);
  GLES_shutdown(); gfxExit();
  return 0;
}
