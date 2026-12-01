/* sdl_main.c - o jogo em qualquer plataforma com SDL2 (Windows, Linux, macOS, Android, iOS, Switch, Vita, Wii U,
 * navegador via Emscripten). Desenho pelo rasterizador de software (gles_soft.c), apresentado numa textura SDL
 * com escala e proporcao; audio pelo mixer da camada (callback SDL); entrada por teclado, controle e toque/mouse.
 *
 * Ambiente:
 *   TCB_ROOT          pasta com assets/ e font.ttf (padrao: SDL_GetBasePath(), ao lado do executavel)
 *   TCB_FRAMES=n      sai depois de n quadros (testes)
 *   TCB_SHOT_DIR/_EVERY  capturas .ppm (testes; combinar com SDL_VIDEODRIVER=dummy)
 * Teclas: setas = direcional, Z = X, X = O, A = quadrado, S = triangulo, Enter = START, Backspace = SELECT,
 * Q/W = L/R, Esc = sair. */
#ifdef AP_SDL
#ifdef TCB_SDL12
#include "sdl12_compat.h"              /* Dreamcast: SDL 1.2 */
#else
#include <SDL.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "android_psp.h"
#include "gles_backend.h"
#include "gles_soft.h"
#include "game_boot.h"
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

extern volatile uint32_t g_hostPadExtra;
extern volatile uint8_t g_hostPadLX, g_hostPadLY;

#ifdef TCB_SDL12
#define g_win_set(w) (g_sdl12_win = (w))
#else
#define g_win_set(w) ((void)0)
#endif
static SDL_Window *g_win; static SDL_Renderer *g_ren; static SDL_Texture *g_tex;
static SDL_GameController *g_pad;
static uint32_t g_keys, g_padBtns; static bool g_quit, g_mouseDown, g_hasTouch = true;
static int g_frames = -1, g_frame, g_shotEvery; static const char *g_shotDir;

static void audio_cb(void *u, Uint8 *stream, int len) { (void)u; Audio_render((int16_t *)stream, len / 4); }

static uint32_t key_bit(SDL_Keycode k) {
  switch (k) {
    case SDLK_UP: return AP_PAD_UP; case SDLK_DOWN: return AP_PAD_DOWN; case SDLK_LEFT: return AP_PAD_LEFT; case SDLK_RIGHT: return AP_PAD_RIGHT;
    case SDLK_z: return AP_PAD_CROSS; case SDLK_x: return AP_PAD_CIRCLE; case SDLK_a: return AP_PAD_SQUARE; case SDLK_s: return AP_PAD_TRIANGLE;
    case SDLK_RETURN: return AP_PAD_START; case SDLK_BACKSPACE: return AP_PAD_SELECT; case SDLK_q: return AP_PAD_L; case SDLK_w: return AP_PAD_R;
    default: return 0;
  }
}
/* Botoes do controle do Dreamcast no SDL 1.2 do KallistiOS: A=0 B=1 X=2 Y=3 L=4 R=5 START=7 (ajuste se o seu controle diferir) */
static uint32_t dc_bit(Uint8 b) {
  switch (b) { case 0: return AP_PAD_CROSS; case 1: return AP_PAD_CIRCLE; case 2: return AP_PAD_SQUARE; case 3: return AP_PAD_TRIANGLE;
               case 7: return AP_PAD_START; case 4: return AP_PAD_L; case 5: return AP_PAD_R; default: return 0; }
}
static uint32_t pad_bit(Uint8 b) {
  switch (b) {   /* layout Xbox/Switch -> PSP: A = X, B = O, X = quadrado, Y = triangulo */
    case SDL_CONTROLLER_BUTTON_A: return AP_PAD_CROSS; case SDL_CONTROLLER_BUTTON_B: return AP_PAD_CIRCLE;
    case SDL_CONTROLLER_BUTTON_X: return AP_PAD_SQUARE; case SDL_CONTROLLER_BUTTON_Y: return AP_PAD_TRIANGLE;
    case SDL_CONTROLLER_BUTTON_START: return AP_PAD_START; case SDL_CONTROLLER_BUTTON_BACK: return AP_PAD_SELECT;
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: return AP_PAD_L; case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: return AP_PAD_R;
    case SDL_CONTROLLER_BUTTON_DPAD_UP: return AP_PAD_UP; case SDL_CONTROLLER_BUTTON_DPAD_DOWN: return AP_PAD_DOWN;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT: return AP_PAD_LEFT; case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: return AP_PAD_RIGHT;
    default: return 0;
  }
}
/* Coordenadas do jogo (480x272). Com SDL_RenderSetLogicalSize o SDL ja entrega os eventos de MOUSE convertidos
 * para a resolucao logica (descontando as barras de proporcao); antes eles eram convertidos de novo e, numa janela
 * 960x544, o clique caia na metade da posicao (o titulo aceitava, os botoes dos menus nao). Os eventos de DEDO vem
 * normalizados (0..1) em relacao a janela: estes sim passam por SDL_RenderWindowToLogical. */
static void clamp_game(float fx, float fy, float *x, float *y) {
  *x = fx < 0 ? 0 : fx > GS_W - 1 ? GS_W - 1 : fx; *y = fy < 0 ? 0 : fy > GS_H - 1 ? GS_H - 1 : fy;
}
#ifndef TCB_SDL12
static void finger_to_game(float nx, float ny, float *x, float *y) {
  int ww, wh; SDL_GetWindowSize(g_win, &ww, &wh); float lx, ly;
  SDL_RenderWindowToLogical(g_ren, (int)(nx * ww), (int)(ny * wh), &lx, &ly); clamp_game(lx, ly, x, y);
}
#endif
/* Teste: TCB_CLICK="quadro:x:y;..." injeta cliques do mouse em PIXELS DA JANELA pela fila do SDL (SDL_PushEvent
 * passa pelo mesmo filtro que converte para coordenadas logicas), segurando 3 quadros. */
typedef struct { int f, x, y; } ClickStep;
static ClickStep g_clicks[64]; static int g_nclicks = -1;
#ifdef TCB_SDL12
static void clicks_fire(int frame) { (void)frame; }
#else
static void clicks_fire(int frame) {
  if (g_nclicks < 0) {
    g_nclicks = 0; const char *e = getenv("TCB_CLICK"); if (!e) return;
    char buf[2048]; snprintf(buf, sizeof buf, "%s", e);
    for (char *st = strtok(buf, ";"); st && g_nclicks < 64; st = strtok(NULL, ";")) {
      ClickStep c; if (sscanf(st, "%d:%d:%d", &c.f, &c.x, &c.y) == 3) g_clicks[g_nclicks++] = c;
    }
  }
  for (int i = 0; i < g_nclicks; i++) {
    int type = frame == g_clicks[i].f ? SDL_MOUSEBUTTONDOWN : frame == g_clicks[i].f + 3 ? SDL_MOUSEBUTTONUP : 0;
    if (!type) continue;
    SDL_Event ev; memset(&ev, 0, sizeof ev); ev.type = type; ev.button.windowID = SDL_GetWindowID(g_win);
    ev.button.button = SDL_BUTTON_LEFT; ev.button.state = type == SDL_MOUSEBUTTONDOWN ? SDL_PRESSED : SDL_RELEASED;
    ev.button.clicks = 1; ev.button.x = g_clicks[i].x; ev.button.y = g_clicks[i].y; SDL_PushEvent(&ev);
  }
}
#endif
static void shot(void) {
  char p[512]; snprintf(p, sizeof p, "%s/f%05d.ppm", g_shotDir, g_frame);
  FILE *f = fopen(p, "wb"); if (!f) return;
  const uint32_t *fb = gles_soft_framebuffer(); fprintf(f, "P6\n%d %d\n255\n", GS_W, GS_H);
  for (int i = 0; i < GS_W * GS_H; i++) { uint8_t q[3] = { fb[i] & 0xFF, (fb[i] >> 8) & 0xFF, (fb[i] >> 16) & 0xFF }; fwrite(q, 1, 3, f); }
  fclose(f);
}

static void events(void) {
  SDL_Event e; float x, y;
  while (SDL_PollEvent(&e)) {
    switch (e.type) {
      case SDL_QUIT: g_quit = true; break;
      case SDL_KEYDOWN: if (e.key.keysym.sym == SDLK_ESCAPE) g_quit = true; g_keys |= key_bit(e.key.keysym.sym); break;
      case SDL_KEYUP: g_keys &= ~key_bit(e.key.keysym.sym); break;
#ifdef TCB_SDL12
      case SDL_JOYBUTTONDOWN: g_padBtns |= dc_bit(e.jbutton.button); break;     /* controle do Dreamcast */
      case SDL_JOYBUTTONUP: g_padBtns &= ~dc_bit(e.jbutton.button); break;
      case SDL_JOYHATMOTION: g_padBtns = (g_padBtns & ~(AP_PAD_UP | AP_PAD_DOWN | AP_PAD_LEFT | AP_PAD_RIGHT)) | ((e.jhat.value & SDL_HAT_UP) ? AP_PAD_UP : 0) | ((e.jhat.value & SDL_HAT_DOWN) ? AP_PAD_DOWN : 0) | ((e.jhat.value & SDL_HAT_LEFT) ? AP_PAD_LEFT : 0) | ((e.jhat.value & SDL_HAT_RIGHT) ? AP_PAD_RIGHT : 0); break;
#else
      case SDL_CONTROLLERDEVICEADDED: if (!g_pad) g_pad = SDL_GameControllerOpen(e.cdevice.which); break;
      case SDL_CONTROLLERBUTTONDOWN: g_padBtns |= pad_bit(e.cbutton.button); break;
      case SDL_CONTROLLERBUTTONUP: g_padBtns &= ~pad_bit(e.cbutton.button); break;
#endif
      case SDL_MOUSEBUTTONDOWN: if (e.button.which == SDL_TOUCH_MOUSEID) break;
        g_mouseDown = true; clamp_game((float)e.button.x, (float)e.button.y, &x, &y); TCB_touch(MotionEvent_ACTION_DOWN, x, y); break;
      case SDL_MOUSEMOTION: if (!g_mouseDown || e.motion.which == SDL_TOUCH_MOUSEID) break;
        clamp_game((float)e.motion.x, (float)e.motion.y, &x, &y); TCB_touch(MotionEvent_ACTION_MOVE, x, y); break;
      case SDL_MOUSEBUTTONUP: if (e.button.which == SDL_TOUCH_MOUSEID || !g_mouseDown) break;
        g_mouseDown = false; clamp_game((float)e.button.x, (float)e.button.y, &x, &y); TCB_touch(MotionEvent_ACTION_UP, x, y); break;
#ifndef TCB_SDL12
      case SDL_FINGERDOWN: case SDL_FINGERMOTION: case SDL_FINGERUP: {   /* toque real (celular, Switch, Vita) */
        finger_to_game(e.tfinger.x, e.tfinger.y, &x, &y);
        TCB_touch(e.type == SDL_FINGERDOWN ? MotionEvent_ACTION_DOWN : e.type == SDL_FINGERUP ? MotionEvent_ACTION_UP : MotionEvent_ACTION_MOVE, x, y);
        break; }
#endif
      default: break;
    }
  }
  g_hostPadExtra = g_keys | g_padBtns;
  if (g_pad) {
    int lx = SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_LEFTX), ly = SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_LEFTY);
    g_hostPadLX = (uint8_t)((lx + 32768) >> 8); g_hostPadLY = (uint8_t)((ly + 32768) >> 8);
  }
}

static void frame(void) {
  clicks_fire(g_frame);
  events();
  TCB_frame(g_hasTouch);
  SDL_UpdateTexture(g_tex, NULL, gles_soft_framebuffer(), GS_W * 4);
  SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255); SDL_RenderClear(g_ren);
  SDL_RenderCopy(g_ren, g_tex, NULL, NULL);                /* SDL_RenderSetLogicalSize faz a proporcao */
  SDL_RenderPresent(g_ren);
  if (g_shotDir && g_shotEvery > 0 && g_frame % g_shotEvery == 0) shot();
  g_frame++;
  if (g_frames >= 0 && g_frame >= g_frames) g_quit = true;
#ifdef __EMSCRIPTEN__
  if (g_quit) emscripten_cancel_main_loop();
#endif
}

int main(int argc, char **argv) {
  (void)argc; (void)argv;
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER | SDL_INIT_EVENTS) != 0) {
    fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); return 1;
  }
  const char *root = getenv("TCB_ROOT");
  char *base = SDL_GetBasePath();
#ifdef TCB_DEFAULT_ROOT
  if (!root) root = TCB_DEFAULT_ROOT;            /* consoles: ux0:data/TapBattle, sdmc:/switch/TapBattle... */
#endif
  if (!root) root = base ? base : ".";
  if (getenv("TCB_FRAMES")) g_frames = atoi(getenv("TCB_FRAMES"));
  g_shotDir = getenv("TCB_SHOT_DIR"); g_shotEvery = getenv("TCB_SHOT_EVERY") ? atoi(getenv("TCB_SHOT_EVERY")) : 0;
  /* Console/celular sem mouse: cursor do controle sempre ativo (como no PSP). TCB_NO_TOUCH=1 forca no PC. */
#if defined(__SWITCH__) || defined(__vita__) || defined(__WIIU__)
  g_hasTouch = false;
#endif
  if (getenv("TCB_NO_TOUCH")) g_hasTouch = false;
  g_win = SDL_CreateWindow("Tap Battle", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, GS_W * 2, GS_H * 2, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
  if (!g_win) { fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError()); return 1; }
  g_win_set(g_win);
  g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!g_ren) g_ren = SDL_CreateRenderer(g_win, -1, 0);
  if (!g_ren) { fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError()); return 1; }
  SDL_RenderSetLogicalSize(g_ren, GS_W, GS_H);
  g_tex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, GS_W, GS_H);
  for (int i = 0; i < SDL_NumJoysticks(); i++) if (SDL_IsGameController(i)) { g_pad = SDL_GameControllerOpen(i); break; }

  SDL_AudioSpec want = {0}, have;
  want.freq = 44100; want.format = AUDIO_S16SYS; want.channels = 2; want.samples = 1024; want.callback = audio_cb;
  SDL_AudioDeviceID dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
  if (!dev) fprintf(stderr, "sem audio: %s\n", SDL_GetError());

  g_gl_backend = gles_backend_soft();
  /* Sem os dados o jogo le estruturas vazias e cai (mesmo caso do "Invalid Memory Access" no PPSSPP): avisa e sai. */
  char need[1024]; snprintf(need, sizeof need, "%s/assets/gamedata.pac", root);
  FILE *probe = fopen(need, "rb");
  if (!probe) {
    char msg[1400];
    snprintf(msg, sizeof msg, "Dados do jogo nao encontrados:\n%s\n\nCopie a pasta assets/ e o font.ttf para a pasta do jogo "
             "(ou defina TCB_ROOT).", need);
    fprintf(stderr, "%s\n", msg);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Tap Battle", msg, g_win);
    return 1;
  }
  fclose(probe);
  if (!AndroidPSP_init() || !TCB_boot(root)) {
    char msg[1200];
    snprintf(msg, sizeof msg, "Falha ao iniciar o jogo (pasta: %s).\nArquivos de dados corrompidos ou memoria insuficiente.", root);
    fprintf(stderr, "%s\n", msg);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Tap Battle", msg, g_win);
    return 1;
  }
  if (dev) SDL_PauseAudioDevice(dev, 0);
#ifdef __EMSCRIPTEN__
  emscripten_set_main_loop(frame, 60, 1);
#else
  while (!g_quit) frame();
#endif
  if (dev) SDL_CloseAudioDevice(dev);
  SDL_Quit();
  SDL_free(base);
  return 0;
}
#endif
