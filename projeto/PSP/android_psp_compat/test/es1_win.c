/* es1_win.c - testa no PC o desenho do port de iOS 3 (src/gles_es1.c) com o OpenGL 1.1 do sistema; ES1_ROT=1 imita a tela em pe do iPhone.
 * Uso: make -f Makefile.es1test SDL2=<pasta do SDL2 mingw>;  HOST_ROOT=pasta ES1_FRAMES=900 ES1_EVERY=60 ./tcb_es1.exe  (capturas em ES1_DIR) */
#include <SDL.h>
#include <SDL_opengl.h>
#include <stdio.h>
#include <stdlib.h>
#include "../src/game_boot.h"
#include "../src/gles_es1.h"
typedef struct GLBackend GLBK; extern const void *g_gl_backend; extern const void *gles_backend_es1(void); extern bool AndroidPSP_init(void);
extern unsigned char ExtraModes_pauseGame;
static int w, h, rot, g_f, g_fr, g_ev; static SDL_Window *win; static unsigned char *px; static Uint32 t0;
extern volatile unsigned g_hostPadExtra; extern unsigned tcb_test_pad(void);
extern void tcb_finger(int, const void *, float, float);
static void input(void) {
  g_hostPadExtra = tcb_test_pad();
  SDL_Event e; while (SDL_PollEvent(&e)) if (e.type == SDL_QUIT) _Exit(0);
  const char *t = getenv("ES1_TAP"); int tf, tx, ty;                       /* "quadro:x:y;..." em pixels do framebuffer */
  for (; t && sscanf(t, "%d:%d:%d", &tf, &tx, &ty) == 3; t = strchr(t, ';') ? strchr(t, ';') + 1 : NULL)
    if (g_f == tf || g_f == tf + 4) { float x, y; gles_es1_unproject(tx, ty, &x, &y); tcb_finger(g_f != tf, px, x, y); }
}
static void present(void) {
  if (g_f % g_ev == 0) { char p[300]; snprintf(p, sizeof p, "%s/e%05d.ppm", getenv("ES1_DIR") ? getenv("ES1_DIR") : ".", g_f); FILE *o = fopen(p, "wb");
    glPixelStorei(GL_PACK_ALIGNMENT, 1); glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, px);
    if (o) { fprintf(o, "P6\n%d %d\n255\n", w, h); for (int y = h - 1; y >= 0; y--) fwrite(px + y * w * 3, 1, w * 3, o); fclose(o); } }
  SDL_GL_SwapWindow(win); if (++g_f >= g_fr) { printf("%u ms\n", SDL_GetTicks() - t0); fflush(stdout); _Exit(0); }
}
static void pump(void) {                                                   /* menu aberto: o jogo espera e so a interface anda */
  static int in; if (in || !ExtraModes_pauseGame) return; in = 1;
  input(); TCB_ui_frame(true); present(); in = 0;
}
extern void Audio_render(short *, int);
static void cb(void *u, Uint8 *s, int n) { Audio_render((short *)s, n / 4); }
int main(int argc, char **argv) {
  rot = getenv("ES1_ROT") != NULL; w = rot ? 320 : 480; h = rot ? 480 : 320;
  g_fr = atoi(getenv("ES1_FRAMES") ? getenv("ES1_FRAMES") : "900"); g_ev = atoi(getenv("ES1_EVERY") ? getenv("ES1_EVERY") : "60");
  SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO); SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
  win = SDL_CreateWindow("ES1", 50, 50, w, h, SDL_WINDOW_OPENGL); SDL_GL_CreateContext(win); SDL_GL_SetSwapInterval(0);
  gles_es1_screen(w, h, rot); g_gl_backend = gles_backend_es1();
  if (!AndroidPSP_init() || !TCB_boot(getenv("HOST_ROOT"))) return 1;
  SDL_AudioSpec a = { .freq = 44100, .format = AUDIO_S16SYS, .channels = 2, .samples = 1024, .callback = cb };
  SDL_AudioDeviceID d = SDL_OpenAudioDevice(NULL, 0, &a, NULL, 0); SDL_PauseAudioDevice(d, 0);
  ap_sleep_hook = pump; px = malloc(w * h * 3); t0 = SDL_GetTicks();
  for (;;) { input(); TCB_frame(true); present(); int left = (int)(t0 + g_f * 17) - (int)SDL_GetTicks(); if (left > 0) SDL_Delay(left); }
}
