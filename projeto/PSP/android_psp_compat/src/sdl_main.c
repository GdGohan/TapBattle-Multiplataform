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
#ifdef __wii__
#include <fat.h>
#endif
#if defined(TCB_DC) && !defined(TCB_DEFAULT_ROOT)
#define TCB_DEFAULT_ROOT "/cd"          /* Dreamcast: definido aqui (aspas escapadas no Makefile viram lixo no kos-cc) */
#endif
#ifdef TCB_SDL12
#include "sdl12_compat.h"              /* Dreamcast: SDL 1.2 */
#else
#include <SDL.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include "android_psp.h"
#include "gles_backend.h"
#include <math.h>
#include "gles_stereo.h"
#include "tcb_camera.h"
#include "xr_openxr.h"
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
#ifdef __vita__
/* Vita: o heap padrao do newlib e pequeno (malloc devolve NULL e o jogo le campos de ponteiro nulo: "address 0x0/0x24" no Vita3K) e a pilha da thread principal
 * e de 256 KB (a conversao Java->C tem funcoes grandes e recursivas). Valores lidos pelo crt0 do vitasdk. */
int _newlib_heap_size_user = 176 * 1024 * 1024;
unsigned int sceUserMainThreadStackSize = 4 * 1024 * 1024;
#endif
static SDL_Window *g_win; static SDL_Renderer *g_ren; static SDL_Texture *g_tex;
#if defined(__3DS__) || defined(_3DS)
/* 3DS: segunda janela na tela de baixo (toque). Menus: o jogo aparece nas duas; na luta, so em uma (TCB_screens). */
extern int TCB_screens(void);
static SDL_Window *g_win2; static SDL_Renderer *g_ren2; static SDL_Texture *g_tex2; static bool g_bottomShown = true;
#endif
static SDL_GameController *g_pad;
#ifndef TCB_SDL12
/* Joystick cru (sem mapeamento de GameController): e o caso do PS2 no SDL2 do ps2sdk-ports. Lido por polling a cada quadro.
 * Ordem dos botoes do driver PS2 do SDL2: 0 triangulo, 1 bola, 2 xis, 3 quadrado, 4 L2, 5 R2, 6 L1, 7 R1, 8 select, 9 start (cada botao
 * apertado aparece no log como "[pad] joy botao N": se o seu controle diferir, ajuste joy_bit). Direcional = hat 0; analogico = eixos 0/1. */
static SDL_Joystick *g_joy;
static uint32_t joy_bit(int b) {
  switch (b) { case 0: return AP_PAD_TRIANGLE; case 1: return AP_PAD_CIRCLE; case 2: return AP_PAD_CROSS; case 3: return AP_PAD_SQUARE;
               case 6: case 4: return AP_PAD_L; case 7: case 5: return AP_PAD_R; case 8: return AP_PAD_SELECT; case 9: return AP_PAD_START; default: return 0; }
}
static void joy_open_any(void) {
  if (g_pad || g_joy) return;
  for (int i = 0; i < SDL_NumJoysticks(); i++) if (!SDL_IsGameController(i)) { g_joy = SDL_JoystickOpen(i); if (g_joy) { fprintf(stderr, "[pad] joystick cru: %s (%d botoes, %d hats, %d eixos)\n", SDL_JoystickName(g_joy), SDL_JoystickNumButtons(g_joy), SDL_JoystickNumHats(g_joy), SDL_JoystickNumAxes(g_joy)); break; } }
}
static uint32_t joy_poll(int *lx, int *ly) {
  uint32_t m = 0; if (!g_joy) return 0;
  SDL_JoystickUpdate();
  int n = SDL_JoystickNumButtons(g_joy); if (n > 16) n = 16;
  for (int i = 0; i < n; i++) if (SDL_JoystickGetButton(g_joy, i)) { m |= joy_bit(i); static unsigned seen; if (!(seen & (1u << i))) { seen |= 1u << i; fprintf(stderr, "[pad] joy botao %d\n", i); } }
  if (SDL_JoystickNumHats(g_joy) > 0) { Uint8 h = SDL_JoystickGetHat(g_joy, 0);
    if (h & SDL_HAT_UP) m |= AP_PAD_UP; if (h & SDL_HAT_DOWN) m |= AP_PAD_DOWN; if (h & SDL_HAT_LEFT) m |= AP_PAD_LEFT; if (h & SDL_HAT_RIGHT) m |= AP_PAD_RIGHT; }
  if (SDL_JoystickNumAxes(g_joy) >= 2) { *lx = SDL_JoystickGetAxis(g_joy, 0); *ly = SDL_JoystickGetAxis(g_joy, 1); }
  return m;
}
#endif
static uint32_t g_keys, g_padBtns; static bool g_quit, g_mouseDown, g_hasTouch = true;
static int g_frames = -1, g_frame, g_shotEvery; static const char *g_shotDir;
/* Resolucao de render (rasterizador por software): fixa (--scale=N) ou automatica (--scale=auto): comeca em 2x nos PCs e
 * ajusta pelo tempo de trabalho por quadro (sobe/desce entre 1x e --max-scale). Teclas: F1-F4 fixam 1-4x, F5 liga/desliga o
 * automatico, F11 tela cheia. */
static bool g_fitDirty = true;   /* GPU: recalcular a area logica (tela larga) antes do proximo quadro */
static int g_scale = 1, g_maxScale = 3; static bool g_auto, g_fullscreen, g_gpu; static int g_winW, g_winH;   /* g_gpu: SDL_Renderer (resolucao = janela) em vez do rasterizador por software */
static double g_workAcc; static int g_workN, g_lastChange, g_capScale = 4;
static uint64_t g_perfFreq;

#ifndef TCB_SDL12
/* Tela cheia sem borda, na resolucao da area de trabalho. */
static void toggle_fullscreen(void) { g_fullscreen = !g_fullscreen; int r = SDL_SetWindowFullscreen(g_win, g_fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0), w, h; SDL_GetWindowSize(g_win, &w, &h); fprintf(stderr, "[janela] tela cheia=%d rc=%d %dx%d\n", g_fullscreen, r, w, h); }
#endif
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
  gles_stereo_unmap(&fx, &fy, (float)GS_W, (float)GS_H);   /* VR: tela dividida -> tela do jogo */
  *x = fx < 0 ? 0 : fx > GS_W - 1 ? GS_W - 1 : fx; *y = fy < 0 ? 0 : fy > GS_H - 1 ? GS_H - 1 : fy;
}
#ifndef TCB_SDL12
static void finger_to_game(float nx, float ny, float *x, float *y) {
  int ww, wh; float lx, ly;
#if defined(__3DS__) || defined(_3DS)
  if (g_win2 && g_bottomShown) {      /* a tela de toque mostra o jogo: o toque normalizado vale para a janela de baixo */
    SDL_GetWindowSize(g_win2, &ww, &wh); SDL_RenderWindowToLogical(g_ren2, (int)(nx * ww), (int)(ny * wh), &lx, &ly); clamp_game(lx, ly, x, y); return;
  }
#endif
  /* O dedo vem normalizado (0..1) em relacao a SUPERFICIE de desenho. No Android, o SDL_GetWindowSize pode ficar com o tamanho de antes
   * do modo imersivo (sem a barra de navegacao, que em paisagem fica NA LATERAL), e a conversao pela janela desalinhava o toque so na
   * horizontal. Aqui o mapeamento usa o mesmo retangulo em que o SDL desenha: tamanho real da saida + viewport/escala do logical size. */
  int ow = 0, oh = 0; float sx = 1, sy = 1; SDL_Rect vp;
  if (SDL_GetRendererOutputSize(g_ren, &ow, &oh) == 0 && ow > 0 && oh > 0) {
    SDL_RenderGetScale(g_ren, &sx, &sy); SDL_RenderGetViewport(g_ren, &vp);
    if (sx > 0 && sy > 0 && vp.w > 0 && vp.h > 0) {
      lx = nx * (float)ow / sx - (float)vp.x; ly = ny * (float)oh / sy - (float)vp.y;
      lx = lx * (float)GS_W / (float)vp.w; ly = ly * (float)GS_H / (float)vp.h;   /* viewport em unidades logicas (= GS_W x GS_H com logical size) */
      clamp_game(lx, ly, x, y); return;
    }
  }
  SDL_GetWindowSize(g_win, &ww, &wh);
  SDL_RenderWindowToLogical(g_ren, (int)(nx * ww), (int)(ny * wh), &lx, &ly); clamp_game(lx, ly, x, y);
}
/* Dedos ativos -> MotionEvent do Android com varios ponteiros (AndroidGLView.onTouchEvent: 0=DOWN, 5=POINTER_DOWN, 2=MOVE, 6=POINTER_UP, 1=UP).
 * Cada dedo ocupa um "slot" 0..4 que vira o pointerId; os ponteiros do evento seguem a ordem dos slots. */
#define FMAX 5
static SDL_FingerID g_fid[FMAX]; static bool g_fused[FMAX]; static float g_fx[FMAX], g_fy[FMAX];
static void finger_event(Uint32 type, SDL_FingerID id, float x, float y) {
  int s = -1;
  for (int i = 0; i < FMAX; i++) if (g_fused[i] && g_fid[i] == id) { s = i; break; }
  if (s < 0) {
    if (type != SDL_FINGERDOWN) return;                       /* MOVE/UP de um dedo que nao conhecemos */
    for (int i = 0; i < FMAX; i++) if (!g_fused[i]) { s = i; break; }
    if (s < 0) return;                                         /* mais de 5 dedos: ignora */
    g_fused[s] = true; g_fid[s] = id;
  }
  g_fx[s] = x; g_fy[s] = y;
  MotionEvent me; memset(&me, 0, sizeof me); me.source = 0x1002;
  int idx = 0, n = 0;
  for (int i = 0; i < FMAX; i++) if (g_fused[i]) { if (i == s) idx = n; me.pointerId[n] = i; me.x[n] = g_fx[i]; me.y[n] = g_fy[i]; n++; }
  me.pointerCount = n; me.actionIndex = idx;
  if (type == SDL_FINGERDOWN) me.action = (n == 1) ? MotionEvent_ACTION_DOWN : (5 | (idx << 8));
  else if (type == SDL_FINGERUP) me.action = (n == 1) ? MotionEvent_ACTION_UP : (6 | (idx << 8));
  else me.action = MotionEvent_ACTION_MOVE;
  TCB_touch_event(&me);
  if (type == SDL_FINGERUP) g_fused[s] = false;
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
  { /* TCB_KEYS="quadro:tecla;...": aperta a tecla (nome do SDL: Z, X, Q, Left...) por 4 quadros, como o teclado real; "Alt+Return" vale; "@x,y" move o mouse */
    static const char *ks; static bool init; if (!init) { init = true; ks = getenv("TCB_KEYS"); }
    for (const char *p = ks; p && *p; p = strchr(p, ';') ? strchr(p, ';') + 1 : NULL) {
      int f; char nm[24]; if (sscanf(p, "%d:%23[^;]", &f, nm) != 2 || (frame != f && frame != f + 4)) continue;
      SDL_Event ev; memset(&ev, 0, sizeof ev);
      if (nm[0] == '@') { if (frame != f) continue; ev.type = SDL_MOUSEMOTION; sscanf(nm + 1, "%d,%d", &ev.motion.x, &ev.motion.y); SDL_PushEvent(&ev); continue; }
      bool alt = !strncmp(nm, "Alt+", 4); ev.type = frame == f ? SDL_KEYDOWN : SDL_KEYUP; ev.key.keysym.mod = alt ? KMOD_LALT : 0;
      ev.key.keysym.sym = SDL_GetKeyFromName(alt ? nm + 4 : nm); SDL_PushEvent(&ev);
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
  const uint32_t *fb = gles_soft_framebuffer(); int sw = GS_W, sh = GS_H; uint32_t *gp = NULL;
  if (g_gpu) { SDL_GetRendererOutputSize(g_ren, &sw, &sh); gp = (uint32_t *)malloc((size_t)sw * sh * 4); if (gp && gles_sdlr_read_pixels(gp, sw, sh)) fb = gp; else { free(gp); fclose(f); return; } }
  fprintf(f, "P6\n%d %d\n255\n", sw, sh);
  for (int i = 0; i < sw * sh; i++) { uint8_t q[3] = { fb[i] & 0xFF, (fb[i] >> 8) & 0xFF, (fb[i] >> 16) & 0xFF }; fwrite(q, 1, 3, f); }
  free(gp); fclose(f);
}
void tcb_shot_now(void) { if (g_shotDir && g_shotDir[0]) shot(); }

extern bool (*ap_plat_osk_hook)(const char *, const char *, char *, size_t, bool);
/* Teclado de texto (EditText do jogo: IP/porta do multiplayer): laço proprio ate Enter/Esc. Teclado fisico ou virtual do SO (SDL_StartTextInput). */
static bool sdl_osk(const char *title, const char *initial, char *out, size_t n, bool numeric) {
#ifdef TCB_SDL12
  (void)title; (void)initial; (void)out; (void)n; (void)numeric; return false;
#else
  char buf[256]; snprintf(buf, sizeof buf, "%s", initial ? initial : "");
  Bitmap *bm = Bitmap_createBitmap(480, 272, Bitmap_Config_ARGB_8888); Canvas *cv = Canvas_new(bm);
  SDL_Texture *tx = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, 480, 272);
  bool ok = false, run = true; uint32_t t0 = SDL_GetTicks();
  SDL_StartTextInput();
  while (run && !g_quit) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) { g_quit = true; run = false; }
      else if (e.type == SDL_TEXTINPUT) {
        for (const char *p = e.text.text; *p; p++) { if (numeric && !((*p >= '0' && *p <= '9') || *p == '.')) continue; size_t l = strlen(buf); if (l + 1 < sizeof buf && l + 1 < n) { buf[l] = *p; buf[l + 1] = 0; } }
      } else if (e.type == SDL_KEYDOWN) {
        SDL_Keycode k = e.key.keysym.sym;
        if (k == SDLK_RETURN || k == SDLK_KP_ENTER) { ok = true; run = false; }
        else if (k == SDLK_ESCAPE) run = false;
        else if (k == SDLK_BACKSPACE) { size_t l = strlen(buf); if (l) buf[l - 1] = 0; }
        else if (k == SDLK_v && (SDL_GetModState() & KMOD_CTRL) && SDL_HasClipboardText()) { char *c = SDL_GetClipboardText(); for (char *p = c; p && *p && *p != '\n'; p++) { if (numeric && !((*p >= '0' && *p <= '9') || *p == '.')) continue; size_t l = strlen(buf); if (l + 1 < sizeof buf && l + 1 < n) { buf[l] = *p; buf[l + 1] = 0; } } SDL_free(c); }
      }
    }
    Bitmap_eraseColor(bm, 0xFF14203Cu);
    Paint p; Paint_init(&p, Paint_ANTI_ALIAS_FLAG); Paint_setColor(&p, Color_WHITE);
    Paint_setTextSize(&p, 18); Canvas_drawText(cv, title && *title ? title : "Enter text", 24, 70, &p);
    Paint_setColor(&p, 0xFF2B3A67u); Canvas_drawRect(cv, 24, 100, 456, 140, &p);
    Paint_setColor(&p, Color_WHITE); Paint_setTextSize(&p, 20);
    char shown[300]; snprintf(shown, sizeof shown, "%s%s", buf, ((SDL_GetTicks() - t0) / 500) % 2 ? "" : "_"); Canvas_drawText(cv, shown, 32, 128, &p);
    Paint_setColor(&p, 0xFFAAAAAAu); Paint_setTextSize(&p, 13); Canvas_drawText(cv, "Enter = OK    Esc = Cancel", 24, 170, &p);
    uint32_t *px = (uint32_t *)malloc(480 * 272 * 4);
    if (px) {
      for (int i = 0; i < 480 * 272; i++) { uint32_t c = bm->pixels[i]; px[i] = (c & 0xFF00FF00u) | ((c >> 16) & 0xFFu) | ((c & 0xFFu) << 16); }   /* ARGB -> ABGR */
      SDL_UpdateTexture(tx, NULL, px, 480 * 4); free(px);
    }
    SDL_RenderClear(g_ren); SDL_RenderCopy(g_ren, tx, NULL, NULL); SDL_RenderPresent(g_ren);
    SDL_Delay(16);
  }
  SDL_StopTextInput();
  SDL_DestroyTexture(tx); Canvas_free(cv); Bitmap_destroy(bm);
  if (ok) snprintf(out, n, "%s", buf);
  return ok;
#endif
}
static void apply_scale(int sc);
static void events(void) {
  SDL_Event e; float x, y;
  while (SDL_PollEvent(&e)) {
    switch (e.type) {
      case SDL_QUIT: g_quit = true; break;
#ifndef TCB_SDL12
      case SDL_WINDOWEVENT: if (e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) g_fitDirty = true; break;
#endif
      case SDL_KEYDOWN: { /* com um menu aberto, Enter confirma e Esc volta */
        bool ui = UiOverlay_active() && !Toast_current();
        if (e.key.keysym.sym == SDLK_ESCAPE) { if (ui) g_keys |= AP_PAD_CIRCLE; else if (!(g_keys & AP_PAD_CIRCLE)) g_quit = true; break; }
        if (ui && e.key.keysym.sym == SDLK_RETURN && !(e.key.keysym.mod & KMOD_ALT)) { g_keys |= AP_PAD_CROSS; break; } }
#ifndef TCB_SDL12
        if (e.key.keysym.sym == SDLK_RETURN && (e.key.keysym.mod & KMOD_ALT)) { if (!e.key.repeat) toggle_fullscreen(); break; }   /* sem apertar START junto */
#endif
        g_keys |= key_bit(e.key.keysym.sym);
#ifndef TCB_SDL12
        if (e.key.keysym.sym >= SDLK_F1 && e.key.keysym.sym <= SDLK_F4) { g_auto = false; apply_scale(e.key.keysym.sym - SDLK_F1 + 1); }
        else if (e.key.keysym.sym == SDLK_F5) { g_auto = !g_auto; g_workAcc = 0; g_workN = 0; fprintf(stderr, "[render] automatico %s\n", g_auto ? "ligado" : "desligado"); }
        else if (e.key.keysym.sym == SDLK_F6 && tcb_camera_mode() >= 0) tcb_camera_next();
        else if (e.key.keysym.sym == SDLK_F8 && tcb_anchor_mode() >= 0) tcb_anchor_next();
        else if (e.key.keysym.sym == SDLK_F7 && tcb_vr_mode() >= 0) tcb_vr_next();
        else if (e.key.keysym.sym == SDLK_F11) toggle_fullscreen();
#endif
        break;
      case SDL_KEYUP:
        if (e.key.keysym.sym == SDLK_ESCAPE) g_keys &= ~AP_PAD_CIRCLE;
        if (e.key.keysym.sym == SDLK_RETURN) g_keys &= ~AP_PAD_CROSS;
        g_keys &= ~key_bit(e.key.keysym.sym); break;
#ifdef TCB_SDL12
      case SDL_JOYBUTTONDOWN: g_padBtns |= dc_bit(e.jbutton.button); break;     /* controle do Dreamcast */
      case SDL_JOYBUTTONUP: g_padBtns &= ~dc_bit(e.jbutton.button); break;
      case SDL_JOYHATMOTION: g_padBtns = (g_padBtns & ~(AP_PAD_UP | AP_PAD_DOWN | AP_PAD_LEFT | AP_PAD_RIGHT)) | ((e.jhat.value & SDL_HAT_UP) ? AP_PAD_UP : 0) | ((e.jhat.value & SDL_HAT_DOWN) ? AP_PAD_DOWN : 0) | ((e.jhat.value & SDL_HAT_LEFT) ? AP_PAD_LEFT : 0) | ((e.jhat.value & SDL_HAT_RIGHT) ? AP_PAD_RIGHT : 0); break;
#else
      case SDL_CONTROLLERDEVICEADDED: if (!g_pad) g_pad = SDL_GameControllerOpen(e.cdevice.which); break;
      case SDL_JOYDEVICEADDED: joy_open_any(); break;
      case SDL_CONTROLLERBUTTONDOWN: g_padBtns |= pad_bit(e.cbutton.button); break;
      case SDL_CONTROLLERBUTTONUP: g_padBtns &= ~pad_bit(e.cbutton.button); break;
#endif
#ifndef TCB_SDL12
      case SDL_MOUSEWHEEL: UiOverlay_wheel(-e.wheel.y * 48); break;
#endif
      case SDL_MOUSEBUTTONDOWN: if (e.button.which == SDL_TOUCH_MOUSEID) break;
        g_mouseDown = true; clamp_game((float)e.button.x, (float)e.button.y, &x, &y); TCB_touch(MotionEvent_ACTION_DOWN, x, y); break;
      case SDL_MOUSEMOTION: if (e.motion.which == SDL_TOUCH_MOUSEID) break;
        clamp_game((float)e.motion.x, (float)e.motion.y, &x, &y); TCB_pointer(x, y); if (g_mouseDown) TCB_touch(MotionEvent_ACTION_MOVE, x, y); break;
      case SDL_MOUSEBUTTONUP: if (e.button.which == SDL_TOUCH_MOUSEID || !g_mouseDown) break;
        g_mouseDown = false; clamp_game((float)e.button.x, (float)e.button.y, &x, &y); TCB_touch(MotionEvent_ACTION_UP, x, y); break;
#ifndef TCB_SDL12
      case SDL_FINGERDOWN: case SDL_FINGERMOTION: case SDL_FINGERUP: {   /* toque real (celular, Switch, Vita): MULTITOQUE (ate 5 dedos) */
        finger_to_game(e.tfinger.x, e.tfinger.y, &x, &y);
        finger_event(e.type, e.tfinger.fingerId, x, y);
        break; }
#endif
      default: break;
    }
  }
  { extern unsigned tcb_test_pad(void); g_hostPadExtra = g_keys | g_padBtns | tcb_test_pad(); }
#ifndef TCB_SDL12
  if (g_joy) { int jx = 0, jy = 0; g_hostPadExtra |= joy_poll(&jx, &jy); g_hostPadLX = (uint8_t)((jx + 32768) >> 8); g_hostPadLY = (uint8_t)((jy + 32768) >> 8); }
#endif
  if (g_pad) {
    int lx = SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_LEFTX), ly = SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_LEFTY);
    g_hostPadLX = (uint8_t)((lx + 32768) >> 8); g_hostPadLY = (uint8_t)((ly + 32768) >> 8);
  }
}

static void apply_scale(int sc) {
  if (g_gpu) return;                                       /* GPU: a resolucao e a da janela */
  if (sc < 1) sc = 1; if (sc > 4) sc = 4;
  if (sc == g_scale) return;
  TCB_resize(sc); g_scale = sc;
  SDL_RenderSetLogicalSize(g_ren, GS_W, GS_H);
  SDL_DestroyTexture(g_tex);
  g_tex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, GS_W, GS_H);
  g_lastChange = g_frame; g_workAcc = 0; g_workN = 0;
  fprintf(stderr, "[render] %dx%d (escala %d)\n", GS_W, GS_H, sc);
}
/* Automatico: a cada 60 quadros compara o TRABALHO medio (sem esperar o vsync) com o orcamento de 60 fps. */
static void auto_scale(double workMs) {
  if (!g_auto || g_gpu) return;
  g_workAcc += workMs; g_workN++;
  if (g_workN < 60) return;
  double avg = g_workAcc / g_workN; g_workAcc = 0; g_workN = 0;
  if (g_frame - g_lastChange < 120) return;
  if (avg > 15.0 && g_scale > 1) { g_capScale = g_scale; apply_scale(g_scale - 1); return; }      /* lento: desce e nao volta */
  double next = avg * ((double)(g_scale + 1) * (g_scale + 1)) / ((double)g_scale * g_scale);       /* custo ~ pixels */
  if (g_scale < g_maxScale && g_scale < g_capScale && next < 11.0 && g_frame - g_lastChange > 600) apply_scale(g_scale + 1);
}
/* Teste: TCB_RESIZE_AT="quadro:escala;..." troca a escala em quadros fixos. */
/* GPU: largura logica com a proporcao da saida (tela larga sem barras, como o jogo original no celular). A altura fica 272 (a UI e
 * o jogo escalam pela altura). Telas mais "quadradas" que 16:9 mantem 480 com barras em cima/embaixo. TCB_WIDE=0 desliga. */
static void gpu_fit(void) {
  g_fitDirty = false;
  if (!g_gpu) return;
  const char *e = getenv("TCB_WIDE"); if (e && *e == '0') return;
  int ow = 0, oh = 0; if (SDL_GetRendererOutputSize(g_ren, &ow, &oh) != 0 || ow <= 0 || oh <= 0) return;
  int w = (int)((double)GS_BASE_H * ow / oh + 0.5); w &= ~1;
  if (w < GS_BASE_W) w = GS_BASE_W; if (w > GS_BASE_H * 12 / 5) w = GS_BASE_H * 12 / 5;   /* ate 2,4:1 */
  if (w == GS_W && GS_H == GS_BASE_H) return;
  TCB_resize_wh(w, GS_BASE_H);
  SDL_RenderSetLogicalSize(g_ren, GS_W, GS_H);
  fprintf(stderr, "[render] GPU: area logica %dx%d (saida %dx%d)\n", GS_W, GS_H, ow, oh);
}
static void resize_script(int frame) {
  const char *e = getenv("TCB_RESIZE_AT"); if (!e) return;
  char buf[256]; snprintf(buf, sizeof buf, "%s", e);
  for (char *st = strtok(buf, ";"); st; st = strtok(NULL, ";")) { int f, sc; if (sscanf(st, "%d:%d", &f, &sc) == 2 && f == frame) apply_scale(sc); }
}

/* Thread_sleep na thread principal enquanto o jogo espera um dialogo (ExtraModes_pauseGame): processa eventos, UI e apresenta o quadro. */
extern bool ExtraModes_pauseGame; extern int32_t TeamMode_size; void TeamMode_showSizeMenu(void);
static void ui_pump(void) { { extern void tcb_test_pause(void); tcb_test_pause(); }
  static bool in; if (in || !ExtraModes_pauseGame || !g_tex && !g_gpu) return; in = true;
  clicks_fire(g_frame); events();
  if (g_quit || (g_frames >= 0 && g_frame >= g_frames)) exit(0);   /* fechar a janela com um menu aberto */
  if (g_gpu) { SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255); SDL_RenderClear(g_ren); TCB_ui_frame(g_hasTouch); SDL_RenderPresent(g_ren); }
  else { TCB_ui_frame(g_hasTouch); SDL_UpdateTexture(g_tex, NULL, gles_soft_framebuffer(), GS_W * 4);
         SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255); SDL_RenderClear(g_ren); SDL_RenderCopy(g_ren, g_tex, NULL, NULL); SDL_RenderPresent(g_ren); }
  g_frame++; if (g_shotDir && g_shotEvery > 0 && g_frame % g_shotEvery == 0) shot();
  in = false;
}
/* Arena no mundo: le o giroscopio e entrega o giro do quadro a tcb_camera.c. */
#if SDL_VERSION_ATLEAST(2, 0, 9)
static SDL_Sensor *g_gyroDev, *g_accDev;
/* Sem giroscopio (ex.: Galaxy A05s): usa a inclinacao medida pelo acelerometro. Virar como um volante olha para os lados;
 * inclinar a tela para cima/baixo olha para cima/baixo. Girar o corpo nao e percebido (a gravidade nao muda). */
static void accel_frame(void) {
  static float f[3], lastYaw, lastPitch; static int started;
  float a[3] = { 0.f, 0.f, 0.f };
  if (SDL_SensorGetData(g_accDev, a, 3) != 0 || (a[0] == 0.f && a[1] == 0.f && a[2] == 0.f)) return;
  for (int i = 0; i < 3; i++) f[i] = started ? f[i] + (a[i] - f[i]) * 0.15f : a[i];     /* tira o tremor */
  float k = SDL_GetDisplayOrientation(0) == SDL_ORIENTATION_LANDSCAPE_FLIPPED ? -1.f : 1.f;
  float yaw = atan2f(-k * f[1], k * f[0]), pitch = atan2f(-f[2], k * f[0]);
  /* quase deitado na mesa o volante nao tem referencia: mantem o ultimo valor */
  if (f[0] * f[0] + f[1] * f[1] < 9.f) yaw = lastYaw;
  float dy = yaw - lastYaw, dp = pitch - lastPitch;
  if (started && fabsf(dy) < 1.f && fabsf(dp) < 1.f) tcb_anchor_rotate(dy * 2.f, dp);   /* volante tem curso curto: ganho 2 */
  lastYaw = yaw; lastPitch = pitch; started = 1;
}
static void gyro_open(void) {
  if (SDL_InitSubSystem(SDL_INIT_SENSOR) == 0)
    for (int i = 0; i < SDL_NumSensors() && !g_gyroDev; i++)
      if (SDL_SensorGetDeviceType(i) == SDL_SENSOR_GYRO) g_gyroDev = SDL_SensorOpen(i);
  for (int i = 0; !g_gyroDev && i < SDL_NumSensors() && !g_accDev; i++)
    if (SDL_SensorGetDeviceType(i) == SDL_SENSOR_ACCEL) g_accDev = SDL_SensorOpen(i);
  tcb_anchor_allow(g_gyroDev != NULL || g_accDev != NULL || getenv("TCB_ANCHOR_TEST") != NULL);
}
static void anchor_frame(void) {
  if (!g_gyroDev && g_accDev) { accel_frame(); return; }
  static uint64_t last; uint64_t now = SDL_GetPerformanceCounter();
  float dt = last ? (float)(now - last) / (float)SDL_GetPerformanceFrequency() : 0.f; last = now;
  if (dt > 0.1f) dt = 0.1f;
  float r[3] = { 0.f, 0.f, 0.f };
  if (g_gyroDev) SDL_SensorGetData(g_gyroDev, r, 3);
  /* eixos do aparelho em pe (x direita, y cima): deitado, o giro para os lados e no eixo x e o para cima/baixo no y */
  float k = SDL_GetDisplayOrientation(0) == SDL_ORIENTATION_LANDSCAPE_FLIPPED ? -1.f : 1.f;
  float yaw = k * r[0], pitch = -k * r[1];
  if (fabsf(yaw) < 0.02f) yaw = 0.f;                  /* deriva do sensor parado */
  if (fabsf(pitch) < 0.02f) pitch = 0.f;
  tcb_anchor_rotate(yaw * dt, pitch * dt);
}
#else
static void gyro_open(void) {}
static void anchor_frame(void) {}
#endif
/* Visor OpenXR: entrega o quadro lado a lado (sai do ar quando a opcao muda). */
static void xr_frame(void) {
  static bool on; static uint32_t *px; static int pw, ph;
  if (tcb_vr_mode() != 3) { if (on) { tcb_xr_stop(); on = false; } return; }
  on = true;
  if (!g_gpu) { tcb_xr_submit(gles_soft_framebuffer(), GS_W, GS_H, true); return; }
  int w = 0, h = 0; SDL_GetRendererOutputSize(g_ren, &w, &h);
  if (w != pw || h != ph) { free(px); px = (uint32_t *)malloc((size_t)w * h * 4); pw = w; ph = h; }
  if (px && gles_sdlr_read_pixels(px, w, h)) tcb_xr_submit(px, w, h, false);
}
static void frame(void) {
  clicks_fire(g_frame);
  events();
  resize_script(g_frame);
  if (g_fitDirty) gpu_fit();                       /* entre quadros: nunca no meio do desenho */
  anchor_frame();
  uint64_t t0 = SDL_GetPerformanceCounter();
  if (g_gpu) {
    SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255); SDL_RenderClear(g_ren);       /* barras da proporcao; o jogo desenha em 480x272 logicos */
    TCB_frame(g_hasTouch);
    xr_frame();
    SDL_RenderPresent(g_ren);
  } else {
  uint64_t tA = SDL_GetPerformanceCounter();
  TCB_frame(g_hasTouch);
  uint64_t tB = SDL_GetPerformanceCounter();
  xr_frame();
  SDL_UpdateTexture(g_tex, NULL, gles_soft_framebuffer(), GS_W * 4);
  uint64_t tC = SDL_GetPerformanceCounter();
  auto_scale((double)(SDL_GetPerformanceCounter() - t0) * 1000.0 / (double)g_perfFreq);
  SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255); SDL_RenderClear(g_ren);
#if defined(__3DS__) || defined(_3DS)
  if (!g_win2 || (TCB_screens() & 1))
#endif
  SDL_RenderCopy(g_ren, g_tex, NULL, NULL);                /* SDL_RenderSetLogicalSize faz a proporcao */
  SDL_RenderPresent(g_ren);
#if defined(__3DS__) || defined(_3DS)
  if (g_win2) {
    static int dark; bool show = (TCB_screens() & 2) != 0;
    if (show) {
      SDL_UpdateTexture(g_tex2, NULL, gles_soft_framebuffer(), GS_W * 4);
      SDL_SetRenderDrawColor(g_ren2, 0, 0, 0, 255); SDL_RenderClear(g_ren2); SDL_RenderCopy(g_ren2, g_tex2, NULL, NULL); SDL_RenderPresent(g_ren2);
    } else if (dark < 3) {          /* apaga os buffers da tela e nao gasta mais nada */
      dark++;
      SDL_SetRenderDrawColor(g_ren2, 0, 0, 0, 255); SDL_RenderClear(g_ren2); SDL_RenderPresent(g_ren2);
    }
    if (show) dark = 0;
    g_bottomShown = show;
  }
#endif
  { /* TCB_FPSLOG=1 (sempre ligado no PS2): ms medios por etapa a cada 60 quadros, para achar o gargalo */
    static int fl = -1; static double aj, au, ap; static int an;
    if (fl < 0) {
#if defined(TCB_PS2) || defined(__3DS__) || defined(_3DS)
      fl = 1;
#else
      fl = getenv("TCB_FPSLOG") != NULL;
#endif
    }
    if (fl) {
      double k = 1000.0 / (double)g_perfFreq; uint64_t tD = SDL_GetPerformanceCounter();
      aj += (double)(tB - tA) * k; au += (double)(tC - tB) * k; ap += (double)(tD - tC) * k;
      if (++an >= 60) { fprintf(stderr, "[fps] jogo+raster %.1f ms | upload %.1f ms | copy+present %.1f ms (media de 60 quadros)\n", aj / an, au / an, ap / an); aj = au = ap = 0; an = 0; }
    }
  }
  }
  if (g_shotDir && g_shotEvery > 0 && g_frame % g_shotEvery == 0) shot();
  g_frame++;
  if (g_frames >= 0 && g_frame >= g_frames) g_quit = true;
#ifdef __EMSCRIPTEN__
  if (g_quit) emscripten_cancel_main_loop();
#endif
}

static void usage(void) {
  fprintf(stderr, "Tap Battle (SDL)\n  --scale=N|auto    resolucao de render: N x 480x272 (1-4) ou auto (padrao nos PCs: comeca em 2 e se ajusta)\n"
          "  --max-scale=N     teto do automatico (padrao 3)\n  --window=WxH      tamanho inicial da janela (padrao 960x544)\n"
          "  --fullscreen      tela cheia\n  --soft | --gpu    rasterizador por software (escala acima) ou GPU/SDL_Renderer (resolucao = janela; padrao nos PCs)\n"
          "  Teclas: F1-F4 = 1x-4x, F5 = automatico (so no modo software), F11 ou Alt+Enter = tela cheia, F6 = camera no cenario, F7 = VR\n"
          "  Ambiente: TCB_ROOT (ou --root=PASTA), TCB_SCALE, TCB_FRAMES, TCB_SHOT_DIR/TCB_SHOT_EVERY\n");
}
#ifdef TCB_PS2
/* PS2: a primeira pasta com assets/gamedata.pac vence. Ordem: --root=/TCB_ROOT (tratados em main), pasta do proprio ELF
 * (funciona em host:, mass:, mc0:, cdrom0: ou dentro de ISO sem configurar nada), depois a lista fixa abaixo.
 * "host:" = raiz do hostfs/ps2link (assets em host:/assets); "host:/TapBattle" = subpasta. cdrom0: le dentro da ISO
 * (somente leitura; ISO9660 so tem nomes em maiusculas: ver platforms/ps2/README.md). */
static int tcb_ps2_has_data(const char *root) {
  char p[320]; FILE *f;
  snprintf(p, sizeof p, "%s/assets/gamedata.pac", root);
  f = fopen(p, "rb");
  if (!f) { snprintf(p, sizeof p, "%s/ASSETS/GAMEDATA.PAC;1", root); f = fopen(p, "rb"); }   /* ISO9660 nivel 1 */
  fprintf(stderr, "[root] %s: %s\n", root, f ? "encontrada" : "ausente");
  if (f) fclose(f);
  return f != NULL;
}
static const char *tcb_ps2_pick_root(const char *argv0) {
  static const char *const cand[] = {
    "mass:/TapBattle", "mass:", "host:/TapBattle", "host:", "mc0:/TapBattle", "mc1:/TapBattle",
    "cdrom0:/TapBattle", "cdrom0:", "cdrom0:/TAPBATTLE", "hdd0:/TapBattle" };
  static char elfdir[260];
  if (argv0 && *argv0) {                                 /* pasta do ELF: "host:/x/tapbattle.elf" -> "host:/x"; "cdrom0:\TAPBATTLE.ELF;1" -> "cdrom0:" */
    snprintf(elfdir, sizeof elfdir, "%s", argv0);
    for (char *c = elfdir; *c; c++) if (*c == '\\') *c = '/';
    char *sl = strrchr(elfdir, '/'), *co = strchr(elfdir, ':');
    if (sl) { *sl = 0; } else if (co) { co[1] = 0; } else elfdir[0] = 0;
    if (sl && sl == elfdir) elfdir[0] = 0;
    if (elfdir[0] && tcb_ps2_has_data(elfdir)) return elfdir;
    if (elfdir[0]) {                                     /* ELF ao lado de uma subpasta TapBattle/ ou assets/ ja coberto acima */
      static char sub[300]; snprintf(sub, sizeof sub, "%s/TapBattle", elfdir);
      if (tcb_ps2_has_data(sub)) return sub;
    }
  }
  for (size_t i = 0; i < sizeof cand / sizeof *cand; i++) {
    if (tcb_ps2_has_data(cand[i])) return cand[i];
  }
  fprintf(stderr, "[root] nenhuma pasta de dados; usando %s\n", TCB_DEFAULT_ROOT);
  return TCB_DEFAULT_ROOT;
}
#endif

#ifdef __ANDROID__
/* Android: a primeira pasta com assets/gamedata.pac vence.
 *   1. Android/data/<pacote>/files (SDL_AndroidGetExternalStoragePath): sem permissao, mas o Android 11+ esconde essa pasta dos gerenciadores de arquivos.
 *   2. Documents/TapBattle, /storage/emulated/0/TapBattle e os equivalentes em /sdcard: precisam de READ_EXTERNAL_STORAGE. O APK usa
 *      targetSdkVersion 28 (assemble.sh), o que mantem o acesso classico ao armazenamento externo mesmo no Android 11+.
 * A permissao e pedida em tempo de execucao (API 23+) por JNI, so se a pasta nao for achada de primeira. */
/* android_psp.h ja define jbyte (uint8_t); o jni.h do NDK define int8_t: renomeia o do jni.h */
#define jbyte jni_jbyte_
#include <jni.h>
#undef jbyte
static bool tcb_android_has_perm(JNIEnv *env, jobject act, jstring perm) {
  jclass c = (*env)->GetObjectClass(env, act);
  jmethodID m = (*env)->GetMethodID(env, c, "checkSelfPermission", "(Ljava/lang/String;)I");
  jint r = m ? (*env)->CallIntMethod(env, act, m, perm) : 0;
  if ((*env)->ExceptionCheck(env)) { (*env)->ExceptionClear(env); r = 0; }   /* API < 23: permissao do manifesto vale */
  (*env)->DeleteLocalRef(env, c);
  return r == 0;                                                             /* PERMISSION_GRANTED */
}
static void tcb_android_request_perm(JNIEnv *env, jobject act, jstring perm) {
  jclass sc = (*env)->FindClass(env, "java/lang/String");
  jobjectArray arr = (*env)->NewObjectArray(env, 1, sc, perm);
  jclass c = (*env)->GetObjectClass(env, act);
  jmethodID m = (*env)->GetMethodID(env, c, "requestPermissions", "([Ljava/lang/String;I)V");
  if (m) (*env)->CallVoidMethod(env, act, m, arr, (jint)7001);
  if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
  (*env)->DeleteLocalRef(env, c); (*env)->DeleteLocalRef(env, arr); (*env)->DeleteLocalRef(env, sc);
}
static bool tcb_android_has_data(const char *dir) {
  char p[512]; snprintf(p, sizeof p, "%s/assets/gamedata.pac", dir);
  FILE *f = fopen(p, "rb"); fprintf(stderr, "[root] %s: %s\n", dir, f ? "encontrada" : "ausente");
  if (f) fclose(f); return f != NULL;
}
/* Procura em <base>/<nome> para varias bases e grafias (o armazenamento do Android diferencia maiusculas: TapBattle != tapbattle).
 * Tambem aceita a propria base (so a pasta files/ do app) e o caso de o usuario ter posto o conteudo em <base>/<nome>/TapBattle. */
static const char *tcb_android_find(const char *const *bases, int nb, bool allowBase) {
  static char found[512];
  static const char *const names[] = { "TapBattle", "tapbattle", "TAPBATTLE", "Tapbattle" };
  for (int i = 0; i < nb; i++) {
    if (!bases[i]) continue;
    if (allowBase && tcb_android_has_data(bases[i])) { snprintf(found, sizeof found, "%s", bases[i]); return found; }
    for (size_t k = 0; k < sizeof names / sizeof *names; k++) {
      snprintf(found, sizeof found, "%s/%s", bases[i], names[k]);
      if (tcb_android_has_data(found)) return found;
    }
  }
  return NULL;
}
/* Captura de audio (RECORD_AUDIO): pedida uma vez, sem bloquear; o jogo funciona mesmo se o usuario negar. */
static void tcb_android_request_audio(void) {
  JNIEnv *env = (JNIEnv *)SDL_AndroidGetJNIEnv(); jobject act = (jobject)SDL_AndroidGetActivity(); if (!env || !act) return;
  jstring perm = (*env)->NewStringUTF(env, "android.permission.RECORD_AUDIO");
  if (perm && !tcb_android_has_perm(env, act, perm)) { fprintf(stderr, "[perm] pedindo captura de audio\n"); tcb_android_request_perm(env, act, perm); }
}
static const char *tcb_android_pick_root(void) {
  const char *own = SDL_AndroidGetExternalStoragePath();
  const char *const ownB[] = { own };
  const char *const sharedB[] = { "/storage/emulated/0/Documents", "/storage/emulated/0", "/sdcard/Documents", "/sdcard",
                                  "/storage/self/primary/Documents", "/storage/self/primary" };
  const char *r;
  fprintf(stderr, "[root] pasta do app: %s\n", own ? own : "(null)");
  if ((r = tcb_android_find(ownB, 1, true))) return r;
  if ((r = tcb_android_find(sharedB, 6, false))) return r;
  JNIEnv *env = (JNIEnv *)SDL_AndroidGetJNIEnv(); jobject act = (jobject)SDL_AndroidGetActivity();
  if (env && act) {
    jstring perm = (*env)->NewStringUTF(env, "android.permission.READ_EXTERNAL_STORAGE");
    if (perm && !tcb_android_has_perm(env, act, perm)) {
      fprintf(stderr, "[root] pedindo permissao de armazenamento...\n");
      tcb_android_request_perm(env, act, perm);
      for (int i = 0; i < 1200 && !tcb_android_has_perm(env, act, perm); i++) { SDL_PumpEvents(); SDL_Delay(50); }   /* ate 60 s */
      if ((r = tcb_android_find(sharedB, 6, false))) return r;
    }
  }
  fprintf(stderr, "[root] dados nao encontrados\n");
  return own;                                                  /* mensagem de "dados nao encontrados" aponta para esta pasta */
}
#endif
#ifdef TCB_PS2
/* PS2 nao tem caixa de mensagem: sem isto uma falha de boot (dados ausentes, memoria) parece "tela preta". Fica VERMELHA; o motivo vai para o console EE. */
static void ps2_fail_screen(SDL_Renderer *r) {
  for (int i = 0; i < 600; i++) { SDL_SetRenderDrawColor(r, 160, 0, 0, 255); SDL_RenderClear(r); SDL_RenderPresent(r); SDL_Delay(16); }
}
#define TCB_FAIL_SCREEN() ps2_fail_screen(g_ren)
#else
#define TCB_FAIL_SCREEN() ((void)0)
#endif

int main(int argc, char **argv) {
  (void)Thread_isMain();   /* fixa a thread do jogo como "principal" (ui_pump / Thread_sleep) */
  bool scaleGiven = false; int rendererArg = 0; const char *rootArg = NULL;     /* 1 = --soft, 2 = --gpu */
  for (int i = 1; i < argc; i++) {
    const char *a = argv[i], *v = strchr(a, '=') ? strchr(a, '=') + 1 : (i + 1 < argc ? argv[i + 1] : "");
    if (!strncmp(a, "--scale", 7)) { scaleGiven = true; if (!strcmp(v, "auto")) g_auto = true; else { gles_soft_request_scale(atoi(v)); g_auto = false; } }
    else if (!strncmp(a, "--max-scale", 11)) { g_maxScale = atoi(v); if (g_maxScale < 1) g_maxScale = 1; if (g_maxScale > 4) g_maxScale = 4; }
    else if (!strncmp(a, "--window", 8)) { sscanf(v, "%dx%d", &g_winW, &g_winH); }
    else if (!strncmp(a, "--root", 6)) { if (*v) rootArg = v; }      /* pasta dos dados (assets/ + font.ttf), em qualquer plataforma */
    else if (!strcmp(a, "--fullscreen")) g_fullscreen = true;
    else if (!strcmp(a, "--soft")) rendererArg = 1;
    else if (!strcmp(a, "--gpu")) rendererArg = 2;
    else if (!strcmp(a, "--help") || !strcmp(a, "-h")) { usage(); return 0; }
  }
#ifdef __WIIU__
  /* Wii U: sem console o fprintf some; grava o log no cartao (Cemu: <sdcard>/wiiu/apps/TapBattle/log.txt). */
  { FILE *lf = NULL; mkdir("fs:/vol/external01/wiiu", 0777); mkdir("fs:/vol/external01/wiiu/apps", 0777); mkdir("fs:/vol/external01/wiiu/apps/TapBattle", 0777);
    lf = freopen("fs:/vol/external01/wiiu/apps/TapBattle/log.txt", "w", stderr);
    if (!lf) lf = freopen("fs:/vol/external01/tapbattle_log.txt", "w", stderr);   /* a pasta do app pode nao existir (ex.: .wuhb em outra pasta) */
    if (lf) setvbuf(stderr, NULL, _IOLBF, 0); }
  fprintf(stderr, "[wiiu] main\n");
#endif
#ifdef __wii__
  if (fatInitDefault()) { if (freopen("sd:/apps/TapBattle/log.txt", "w", stderr)) setvbuf(stderr, NULL, _IOLBF, 0); }   /* sem console: log no cartao */
#endif
#ifdef __vita__
  SDL_SetHint(SDL_HINT_RENDER_DRIVER, "VITA gxm");   /* nome exato do driver: com outro o SDL abre o vitaGL antes, que cria um 2o contexto GXM e derruba o jogo */
#endif
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER | SDL_INIT_EVENTS) != 0) {
    fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); return 1;
  }
  const char *root = rootArg ? rootArg : getenv("TCB_ROOT");
  char *base = SDL_GetBasePath();
#ifdef __ANDROID__
  /* tela cheia imersiva (barras do sistema escondidas) e so paisagem, seguindo o sensor (os dois sentidos) */
  g_fullscreen = true; SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
  tcb_android_request_audio();
  if (!root) root = tcb_android_pick_root();
#endif
#ifdef TCB_PS2
  if (!root) root = tcb_ps2_pick_root(argc > 0 ? argv[0] : NULL);
#endif
#ifdef __WIIU__
  if (!root) { /* mesma pasta do .wuhb/.rpx, ou o conteudo embutido no wuhb */
    static const char *c[] = { "fs:/vol/external01/wiiu/apps/TapBattle", "/vol/external01/wiiu/apps/TapBattle", "fs:/vol/content", "/vol/content", NULL };
    for (int i = 0; c[i] && !root; i++) { char t[512]; snprintf(t, sizeof t, "%s/assets/gamedata.pac", c[i]); FILE *f = fopen(t, "rb");
      fprintf(stderr, "[root] %s: %s\n", c[i], f ? "encontrada" : "ausente"); if (f) { fclose(f); root = c[i]; } }
    /* varre <cartao>/(qualquer)/apps/(qualquer): o usuario pode ter colocado a pasta noutro lugar (ex.: sdcard/outra/apps/TapBattle) */
    static char found[512];
    const char *top = "fs:/vol/external01";
    DIR *d1 = root ? NULL : opendir(top);
    for (struct dirent *e1; d1 && !root && (e1 = readdir(d1)); ) {
      if (e1->d_name[0] == '.') continue;
      char p1[512]; snprintf(p1, sizeof p1, "%s/%s/apps", top, e1->d_name); DIR *d2 = opendir(p1);
      for (struct dirent *e2; d2 && !root && (e2 = readdir(d2)); ) {
        if (e2->d_name[0] == '.') continue;
        char t[600]; snprintf(t, sizeof t, "%s/%s/assets/gamedata.pac", p1, e2->d_name); FILE *f = fopen(t, "rb");
        fprintf(stderr, "[root] %s/%s: %s\n", p1, e2->d_name, f ? "encontrada" : "ausente");
        if (f) { fclose(f); snprintf(found, sizeof found, "%s/%s", p1, e2->d_name); root = found; }
      }
      if (d2) closedir(d2);
    }
    if (d1) closedir(d1);
  }
#endif
#if defined(__APPLE__) && defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE
  if (!root && getenv("HOME")) {                 /* pasta Documents do app (iTunes/Arquivos); se os dados vieram dentro do .app, usa os de la */
    static char docs[512]; char t[1024]; FILE *f = NULL; snprintf(docs, sizeof docs, "%s/Documents", getenv("HOME"));
    snprintf(t, sizeof t, "%s/assets/gamedata.pac", docs); f = fopen(t, "rb");
    if (!f && base) { snprintf(t, sizeof t, "%s/assets/gamedata.pac", base); FILE *g = fopen(t, "rb"); if (g) { fclose(g); root = base; } }
    if (f) fclose(f);
    if (!root) root = docs;
  }
#endif
#ifdef TCB_DEFAULT_ROOT
  if (!root) root = TCB_DEFAULT_ROOT;            /* consoles: ux0:data/TapBattle, sdmc:/switch/TapBattle... */
#endif
  if (!root) root = base ? base : ".";
#if !defined(TCB_LOWMEM) && !defined(TCB_SDL12) && !defined(__3DS__) && !defined(_3DS)
  tcb_vr_allow(true);                                      /* tela dividida por olho: menu "Modos de Jogo", Config/CameraVR.ini ou TCB_STEREO=phone|sbs|openxr */
  gyro_open();
  if (tcb_vr_boot(root) == 3 && rendererArg == 0) {        /* visor: o quadro vai pela CPU e o alfa dele mostra a camera do visor */
    rendererArg = 1;
  }
#endif
  if (getenv("TCB_FRAMES")) g_frames = atoi(getenv("TCB_FRAMES"));
  g_shotDir = getenv("TCB_SHOT_DIR"); g_shotEvery = getenv("TCB_SHOT_EVERY") ? atoi(getenv("TCB_SHOT_EVERY")) : 0;
  /* Console/celular sem mouse: cursor do controle sempre ativo (como no PSP). TCB_NO_TOUCH=1 forca no PC. */
#if defined(__SWITCH__) || defined(__vita__) || defined(__WIIU__)
  g_hasTouch = false;
#endif
  if (getenv("TCB_NO_TOUCH")) g_hasTouch = false;
  if (g_winW < 160 || g_winH < 90) { g_winW = GS_BASE_W * 2; g_winH = GS_BASE_H * 2; }
#if defined(TCB_PS2) || defined(__3DS__) || defined(_3DS)
  { /* PS2/3DS: a janela tem que ter o tamanho do modo de video (ex.: 640x448). Com 960x544 o SDL centraliza o quadro 480x272 numa area que nao existe: textura deslocada. */
    SDL_DisplayMode dm; if (SDL_GetDesktopDisplayMode(0, &dm) == 0 && dm.w > 0 && dm.h > 0) { g_winW = dm.w; g_winH = dm.h; } else { g_winW = 640; g_winH = 448; }
    fprintf(stderr, "[video] janela %dx%d (quadro do jogo %dx%d)\n", g_winW, g_winH, GS_BASE_W, GS_BASE_H);
  }
#endif
  g_win = SDL_CreateWindow("Tap Battle", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, g_winW, g_winH, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI | (g_fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0));
  if (!g_win) { fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError()); return 1; }
  g_win_set(g_win);
  g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!g_ren) g_ren = SDL_CreateRenderer(g_win, -1, 0);
  if (!g_ren) { fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError()); return 1; }
  /* GPU nos PCs e no Wii U (SDL_Renderer acelerado; a CPU do Wii U dava 11 a 26 quadros/s); software nos demais (celular/consoles/web) ou com --soft / TCB_RENDERER=soft. */
  { bool want = true;
#if defined(__EMSCRIPTEN__) || defined(TCB_SDL12) || defined(TCB_LOWMEM) || defined(__vita__) || defined(__SWITCH__) || defined(__3DS__) || defined(_3DS) || defined(_EE) || defined(__dreamcast__) || defined(__DREAMCAST__) || defined(_arch_dreamcast)
    want = false;
#endif
#if defined(__APPLE__) && defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE && defined(__LP64__)          /* iOS: SDL.h ja inclui TargetConditionals.h. Os de 32 bits (iPhone 4 e 5) sao lentos demais para desenhar pela CPU */
    want = false;
#endif
#ifndef TCB_SDL12
    { SDL_version v; SDL_GetVersion(&v); if (SDL_VERSIONNUM(v.major, v.minor, v.patch) < SDL_VERSIONNUM(2, 0, 18)) want = false; }   /* SDL do aparelho mais antigo que o da compilacao: sem SDL_RenderGeometry */
#endif
    const char *re = getenv("TCB_RENDERER"); bool forced = false;
    if (re && !strcmp(re, "soft")) want = false; if (re && !strcmp(re, "gpu")) { want = true; forced = true; }
    if (rendererArg == 1) want = false; if (rendererArg == 2) { want = true; forced = true; }
    SDL_RendererInfo ri; if (want && !forced && (SDL_GetRendererInfo(g_ren, &ri) != 0 || !(ri.flags & SDL_RENDERER_ACCELERATED))) want = false;   /* sem GPU (ex.: driver dummy): software */
    if (want && gles_backend_sdlr()) { g_gpu = true; gles_sdlr_set_renderer(g_ren); gles_soft_request_scale(1); fprintf(stderr, "[render] GPU (SDL_Renderer): resolucao = janela\n"); }
  }
  for (int i = 0; i < SDL_NumJoysticks(); i++) if (SDL_IsGameController(i)) { g_pad = SDL_GameControllerOpen(i); break; }
#ifndef TCB_SDL12
  joy_open_any();                                          /* sem mapeamento de controle (PS2): usa o joystick cru */
  fprintf(stderr, "[pad] %d joystick(s), controle mapeado: %s\n", SDL_NumJoysticks(), g_pad ? "sim" : "nao");
#endif

  SDL_AudioSpec want = {0}, have;
  want.freq = 44100; want.format = AUDIO_S16SYS; want.channels = 2; want.samples = 1024; want.callback = audio_cb;
#if defined(__3DS__) || defined(_3DS)
  extern void ctr_dsp_begin(void), ctr_dsp_end(void); ctr_dsp_begin();
#endif
  SDL_AudioDeviceID dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
#if defined(__3DS__) || defined(_3DS)
  ctr_dsp_end();
#endif
  if (!dev) fprintf(stderr, "sem audio: %s\n", SDL_GetError());

  g_gl_backend = g_gpu ? gles_backend_sdlr() : gles_backend_soft();
  /* Sem os dados o jogo le estruturas vazias e cai (mesmo caso do "Invalid Memory Access" no PPSSPP): avisa e sai. */
  char need[1024]; snprintf(need, sizeof need, "%s/assets/gamedata.pac", root);
  FILE *probe = fopen(need, "rb");
  if (!probe) {
    char msg[1400];
    snprintf(msg, sizeof msg, "Dados do jogo nao encontrados:\n%s\n\nCopie a pasta assets/ e o font.ttf para a pasta do jogo "
             "(ou defina TCB_ROOT).", need);
    fprintf(stderr, "%s\n", msg);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Tap Battle", msg, g_win);
    TCB_FAIL_SCREEN();
    return 1;
  }
  fclose(probe);
  fprintf(stderr, "[boot] dados em %s; iniciando o jogo...\n", root);
  if (!AndroidPSP_init() || !TCB_boot(root)) {
    char msg[1200];
    snprintf(msg, sizeof msg, "Falha ao iniciar o jogo (pasta: %s).\nArquivos de dados corrompidos ou memoria insuficiente.", root);
    fprintf(stderr, "%s\n", msg);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Tap Battle", msg, g_win);
    TCB_FAIL_SCREEN();
    return 1;
  }
  ap_plat_osk_hook = sdl_osk;
  ap_sleep_hook = ui_pump;
  SDL_RenderSetLogicalSize(g_ren, GS_W, GS_H);                  /* depois do boot: GS_W/GS_H ja sao os definitivos */
  if (!g_gpu) g_tex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, GS_W, GS_H);
#if defined(__3DS__) || defined(_3DS)
  { /* tela de baixo (320x240) = segunda "tela" do SDL; se o SDL nao a expuser, segue so com a de cima */
    g_win2 = SDL_CreateWindow("Tap Battle (toque)", SDL_WINDOWPOS_UNDEFINED_DISPLAY(1), SDL_WINDOWPOS_UNDEFINED_DISPLAY(1), 320, 240, 0);
    if (g_win2) { g_ren2 = SDL_CreateRenderer(g_win2, -1, 0); if (g_ren2) { SDL_RenderSetLogicalSize(g_ren2, GS_W, GS_H);
        g_tex2 = SDL_CreateTexture(g_ren2, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, GS_W, GS_H); } }
    if (!g_win2 || !g_ren2 || !g_tex2) { fprintf(stderr, "[3ds] tela de baixo indisponivel: %s\n", SDL_GetError()); if (g_tex2) SDL_DestroyTexture(g_tex2); if (g_ren2) SDL_DestroyRenderer(g_ren2); if (g_win2) SDL_DestroyWindow(g_win2); g_tex2 = NULL; g_ren2 = NULL; g_win2 = NULL; }
    else fprintf(stderr, "[3ds] tela de baixo ligada (menus nas duas telas, luta em uma)\n");
  }
#endif
  g_scale = GS_W / GS_BASE_W; g_perfFreq = SDL_GetPerformanceFrequency();
  if (!scaleGiven && getenv("TCB_SCALE") == NULL) g_auto = g_scale > 1 && !g_gpu;      /* padrao: automatico so onde o render e > 1x (PCs) */
  if (g_auto && g_maxScale < g_scale) g_maxScale = g_scale;
  if (g_auto) fprintf(stderr, "[render] automatico: %dx%d, teto %dx (F1-F4 fixam, F5 alterna)\n", GS_W, GS_H, g_maxScale);
  if (dev) SDL_PauseAudioDevice(dev, 0);
#ifdef __EMSCRIPTEN__
  emscripten_set_main_loop(frame, 60, 1);
#else
  while (!g_quit) frame();
#endif
  tcb_xr_stop();
  if (dev) SDL_CloseAudioDevice(dev);
  SDL_Quit();
  SDL_free(base);
  return 0;
}
#endif
