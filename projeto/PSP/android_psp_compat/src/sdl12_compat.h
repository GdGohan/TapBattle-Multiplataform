#ifndef SDL12_COMPAT_H
#define SDL12_COMPAT_H
/* Camada SDL2 -> SDL 1.2 para o Dreamcast (KallistiOS/kos-ports SDL 1.2). So cobre o que sdl_main.c usa.
 * Tela: SDL_SetVideoMode(640, 480, 16) e o quadro 480x272 do jogo e copiado centralizado (RGB565), sem escala (o SH-4 nao
 * aguentaria escalar a 60 quadros). Teclado, mouse, joystick (controle do DC) e audio sao diretos. */
#include <SDL/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef SDLKey SDL_Keycode;
typedef int SDL_AudioDeviceID;
typedef SDL_Joystick SDL_GameController;
typedef struct { SDL_Surface *scr; int w, h; } SDL_Window;
typedef struct { int unused; } SDL_Renderer;
typedef struct { uint32_t *px; int w, h; } SDL_Texture;

#define SDL_INIT_GAMECONTROLLER SDL_INIT_JOYSTICK
#define SDL_INIT_EVENTS 0
#define SDL_WINDOWPOS_CENTERED 0
#define SDL_WINDOW_RESIZABLE 0
#define SDL_WINDOW_ALLOW_HIGHDPI 0
#define SDL_RENDERER_ACCELERATED 0
#define SDL_RENDERER_PRESENTVSYNC 0
#define SDL_PIXELFORMAT_ABGR8888 0
#define SDL_TEXTUREACCESS_STREAMING 0
#define SDL_MESSAGEBOX_ERROR 0
#define SDL_TOUCH_MOUSEID 0xFFFFFFFFu
#define SDL_WINDOW_FULLSCREEN_DESKTOP 0
static inline uint64_t SDL_GetPerformanceCounter(void) { return (uint64_t)SDL_GetTicks() * 1000u; }
static inline uint64_t SDL_GetPerformanceFrequency(void) { return 1000000u; }
/* constantes do controle SDL2 (so para compilar; no DC os botoes vem do joystick, ver sdl_main.c) */
enum { SDL_CONTROLLER_BUTTON_A, SDL_CONTROLLER_BUTTON_B, SDL_CONTROLLER_BUTTON_X, SDL_CONTROLLER_BUTTON_Y, SDL_CONTROLLER_BUTTON_BACK,
       SDL_CONTROLLER_BUTTON_START, SDL_CONTROLLER_BUTTON_LEFTSHOULDER, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,
       SDL_CONTROLLER_BUTTON_DPAD_UP, SDL_CONTROLLER_BUTTON_DPAD_DOWN, SDL_CONTROLLER_BUTTON_DPAD_LEFT, SDL_CONTROLLER_BUTTON_DPAD_RIGHT };
enum { SDL_CONTROLLER_AXIS_LEFTX = 0, SDL_CONTROLLER_AXIS_LEFTY = 1 };

static SDL_Window *g_sdl12_win;
static inline char *SDL_GetBasePath(void) { return NULL; }
#ifndef SDL_free   /* SDL 1.2 do kos-ports ja define SDL_free como macro para free */
static inline void SDL_free(void *p) { free(p); }
#endif
static inline int SDL_GetRendererOutputSize(SDL_Renderer *r, int *w, int *h) { (void)r; if (w) *w = 640; if (h) *h = 480; return 0; }
static inline int SDL_ShowSimpleMessageBox(int f, const char *t, const char *m, SDL_Window *w) { (void)f; (void)w; fprintf(stderr, "%s: %s\n", t, m); return 0; }
static inline SDL_Window *SDL_CreateWindow(const char *t, int x, int y, int w, int h, int fl) {
  (void)x; (void)y; (void)w; (void)h; (void)fl; SDL_WM_SetCaption(t, t);
  SDL_Surface *s = SDL_SetVideoMode(640, 480, 16, SDL_SWSURFACE); if (!s) return NULL;
  SDL_ShowCursor(SDL_DISABLE);
  SDL_Window *win = (SDL_Window *)calloc(1, sizeof *win); if (win) { win->scr = s; win->w = 640; win->h = 480; } return win;
}
static inline SDL_Renderer *SDL_CreateRenderer(SDL_Window *w, int i, int fl) { (void)w; (void)i; (void)fl; return (SDL_Renderer *)calloc(1, sizeof(SDL_Renderer)); }
typedef struct { unsigned flags; } SDL_RendererInfo;   /* SDL 1.2 nao tem GPU/renderer: sempre software */
static inline int SDL_GetRendererInfo(SDL_Renderer *r, SDL_RendererInfo *i) { (void)r; i->flags = 0; return 0; }
static inline void SDL_RenderSetLogicalSize(SDL_Renderer *r, int w, int h) { (void)r; (void)w; (void)h; }
static inline void SDL_GetWindowSize(SDL_Window *w, int *ww, int *wh) { *ww = w ? w->w : 640; *wh = w ? w->h : 480; }
static inline SDL_Texture *SDL_CreateTexture(SDL_Renderer *r, int fmt, int acc, int w, int h) {
  (void)r; (void)fmt; (void)acc; SDL_Texture *t = (SDL_Texture *)calloc(1, sizeof *t);
  if (t) { t->w = w; t->h = h; t->px = (uint32_t *)calloc((size_t)w * h, 4); } return t;
}
static inline void SDL_DestroyTexture(SDL_Texture *t) { if (t) { free(t->px); free(t); } }
static inline int SDL_UpdateTexture(SDL_Texture *t, const void *rect, const void *pixels, int pitch) { (void)rect; (void)pitch; memcpy(t->px, pixels, (size_t)t->w * t->h * 4); return 0; }
static inline int SDL_SetRenderDrawColor(SDL_Renderer *r, int a, int b, int c, int d) { (void)r; (void)a; (void)b; (void)c; (void)d; return 0; }
static inline int SDL_RenderClear(SDL_Renderer *r) { (void)r; if (g_sdl12_win) SDL_FillRect(g_sdl12_win->scr, NULL, 0); return 0; }
/* ABGR8888 (R no byte baixo) -> RGB565, centralizado */
static inline int SDL_RenderCopy(SDL_Renderer *r, SDL_Texture *t, const void *a, const void *b) {
  (void)r; (void)a; (void)b; if (!g_sdl12_win || !t) return -1;
  SDL_Surface *s = g_sdl12_win->scr; int ox = (s->w - t->w) / 2, oy = (s->h - t->h) / 2; if (ox < 0) ox = 0; if (oy < 0) oy = 0;
  if (SDL_MUSTLOCK(s)) SDL_LockSurface(s);
  for (int y = 0; y < t->h && y + oy < s->h; y++) {
    uint16_t *d = (uint16_t *)((uint8_t *)s->pixels + (size_t)(y + oy) * s->pitch) + ox; const uint32_t *p = t->px + (size_t)y * t->w;
    for (int x = 0; x < t->w && x + ox < s->w; x++) { uint32_t c = p[x]; d[x] = (uint16_t)(((c & 0xF8) << 8) | (((c >> 8) & 0xFC) << 3) | (((c >> 16) & 0xF8) >> 3)); }
  }
  if (SDL_MUSTLOCK(s)) SDL_UnlockSurface(s);
  return 0;
}
static inline void SDL_RenderPresent(SDL_Renderer *r) { (void)r; if (g_sdl12_win) SDL_Flip(g_sdl12_win->scr); }
/* controle: o DC e um joystick SDL */
static inline int SDL_IsGameController(int i) { (void)i; return 1; }
static inline SDL_GameController *SDL_GameControllerOpen(int i) { return SDL_JoystickOpen(i); }
static inline int SDL_GameControllerGetAxis(SDL_GameController *p, int axis) { return SDL_JoystickGetAxis(p, axis); }
/* audio: dispositivo unico */
static inline SDL_AudioDeviceID SDL_OpenAudioDevice(const char *n, int cap, const SDL_AudioSpec *want, SDL_AudioSpec *have, int allowed) {
  (void)n; (void)cap; (void)allowed; return SDL_OpenAudio((SDL_AudioSpec *)want, have) == 0 ? 1 : 0;
}
static inline void SDL_PauseAudioDevice(SDL_AudioDeviceID d, int p) { (void)d; SDL_PauseAudio(p); }
static inline void SDL_CloseAudioDevice(SDL_AudioDeviceID d) { (void)d; SDL_CloseAudio(); }
#endif
