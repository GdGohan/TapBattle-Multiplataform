/* game_boot.c - inicializacao e quadro do jogo traduzido, comuns as plataformas nao-PSP (SDL2 e outras).
 * Mesmo fluxo de src/game_main.c (PSP) e test/host_game.c (harness): equivale ao touhouflowerstap.onCreate
 * + AndroidGLRender.onSurfaceCreated/onDrawFrame do Android. */
#ifndef __PSP__
#include <stdlib.h>
#include <math.h>
#include "android_psp.h"
#include "j2c_all.h"
#include "ap_prof.h"
#include "game_boot.h"
#include "mod_boot.h"
#include "gles_soft.h"
extern void TCB_video_frame(void);

static GlobalWork *g_gw;
static AndroidGLView *g_view;
static touhouflowerstap *g_activity;
static InputDispatcher g_in;
static Context *g_ctx;
static int g_stage;   /* 1 = tela de mods aberta (jogo ainda nao carregado); 0 = jogo rodando */
/* Com ES 1.1 (TCB_GLES1) o jogo recebe o proprio GL10 (activeGL(raw)); o Java checa "gl == null" e desiste de criar texturas/desenhar. */
static int32_t g_gl10_token[4];   /* __cls = 0: J2C_isinst/j2c_virt leem o 1o int32 e tratam como "nenhuma classe" */
#define HOST_GL10 ((GL10 *)&g_gl10_token)

static void on_key(const KeyEvent *e, void *user) {
  (void)user; if (!g_activity || !e) return;
  if (UiOverlay_key(e)) return;                              /* dialogo/toast aberto: a UI do Android fica com a tecla */
  if (g_stage) return;
  if (e->action == KeyEvent_ACTION_DOWN) touhouflowerstap_onKeyDown(g_activity, e->keyCode, (KeyEvent *)e);
  else if (e->action == KeyEvent_ACTION_UP) touhouflowerstap_onKeyUp(g_activity, e->keyCode, (KeyEvent *)e);
}
static void on_touch(const MotionEvent *e, void *user) { (void)user; if (UiOverlay_touch(e, (float)GS_H / GS_BASE_H)) return; if (!g_stage && g_view && e) AndroidGLView_onTouchEvent(g_view, (MotionEvent *)e); }
static void on_motion(const MotionEvent *e, void *user) { (void)user; if (g_stage) return; if (UiOverlay_active() && !UiRoot_keysPass(UiOverlay_root())) return; if (g_activity && e) touhouflowerstap_onGenericMotionEvent(g_activity, (MotionEvent *)e); }

#define ARR(v, n) do { if ((v) == NULL) (v) = J2C_NEWARR(int32_t, (n)); } while (0)

#ifdef TCB_NDS
#define HP(w) Log_wf("heap", "%s: %d KB", w, (int)(ap_plat_heap_used() >> 10))   /* NDS: onde vai o heap do boot (log em sd:/TapBattle/log.txt) */
#else
#define HP(w) ((void)0)
#endif
static bool boot_stage2(void);
bool TCB_boot(const char *root) {
  J2C_str_set_main_thread();
  gles_soft_set_scale(gles_soft_scale_default());     /* PC: 960x544; consoles/celular: 480x272 */
  ap_net_init();                           /* sockets do SDK (Windows/3DS/Switch/Vita/Wii U/DC); no PSP e a platform_net_psp.c */
  Typeface_loadDefaultFrom(root);          /* font.ttf (japones) na pasta do jogo */
  HP("antes clinit"); j2c_clinit_all(); HP("apos clinit");
  Display_configure(GS_W, GS_H, (float)GS_H / GS_BASE_H);        /* density = escala: os dp da UI do Android acompanham o render */
  if (!GLES_init(GS_W, GS_H)) { Log_e("boot", "GLES_init falhou"); return false; }
  HP("apos GLES_init");
  Context *ctx = Context_new(root, "com.gdgohan.tapbattle");
  g_ctx = ctx;
  g_activity = touhouflowerstap_new();
  g_gw = GlobalWork_new(); g_gw->context = ctx;
  g_view = AndroidGLView_new(ctx);
  Utility_activ = ctx; AndroidData_assets = true; AndroidData_Android14 = true;
  Utility_SetGlobalWork(g_gw);
  Input_init(&g_in, GS_W, GS_H);
  g_in.onKey = on_key; g_in.onTouch = on_touch; g_in.onGenericMotion = on_motion;
  g_in.cursorSpeed *= (float)GS_H / GS_BASE_H;                /* cursor do controle em pixels da tela */
  /* Carregador de mods: com Mods/<nome>/ a tela aparece antes de o jogo ler qualquer dado; o resto do boot espera a escolha. */
  if (!tcb_mod_begin(ctx)) { g_stage = 1; return true; }
  return boot_stage2();
}

/* Segunda etapa do boot: o jogo em si (depois da escolha do mod, se havia). */
static bool boot_stage2(void) {
  Context *ctx = g_ctx;
  if (Utility_bo == NULL) Utility_bo = ByteArrayOutputStream_new();
  if (Utility_arr == NULL) Utility_arr = J2C_NEWARR(int8_t, 1024);
  if (Utility_gamepad == NULL) Utility_gamepad = GamepadInput_new();
  if (Utility_activeThisFrame == NULL) Utility_activeThisFrame = J2CList_new();
  if (Utility_activeLastFrame == NULL) Utility_activeLastFrame = J2CList_new();
  if (Utility_GIFtex == NULL) Utility_GIFtex = J2CList_new();
  Graphics2D_Init(Graphics2D_getInstance());
  ARR(TCBManajer_TapXPos, 5); ARR(TCBManajer_TapYPos, 5); ARR(TCBManajer_TapPullXPos, 5); ARR(TCBManajer_TapPullYPos, 5);
  ARR(TCBManajer_TapType, 5); ARR(TCBManajer_TouchesStatus, 5); ARR(TCBManajer_TouchesXPos, 5); ARR(TCBManajer_TouchesYPos, 5);
  ARR(TCBManajer_TouchesXPosGame, 5); ARR(TCBManajer_TouchesYPosGame, 5);
  ARR(TCBManajer__screenoffect_frame, 6); ARR(TCBManajer__screeneffect, 6);
  HP("antes pspCreate"); touhouflowerstap_pspCreate(g_activity); HP("apos pspCreate");
  ARR(TCBManajer_CreatedAct, 31); ARR(TCBManajer_LoadFilter, 31); ARR(TCBManajer_iReqSEBuf, 5);
  if (!TCBManajer_Init((TCBManajer *)g_view->glRenderer->tm, g_gw)) { Log_e("boot", "TCBManajer_Init falhou (gamedata.pac/text00.pac)"); return false; }
  if (getenv("TCB_DUMP161")) {     /* diagnostico: tabela 161 do gamedata (posicao -> numero do BGM + 1, e se repete) */
    TCBManajer *tm = (TCBManajer *)g_view->glRenderer->tm; GameData *gd = tm->pGameData;
    for (int r = 0; r < 70; r++) { int32_t o = gd->piGameDataPos[161] + gd->piGameDataXSize[161] * r; fprintf(stderr, "[T161] %d: bgm=%d loop=%d\n", r, (int)gd->piGameData[o] - 1, (int)gd->piGameData[o + 1]); }
  }
  HP("apos TCBManajer_Init");
#ifdef TCB_MEMTRACE
  { extern void J2C_mem_trace_top(int); J2C_mem_trace_top(12); }
#endif
  AndroidGLView_setGlobalWork(g_view, g_gw);
  g_activity->gw = g_gw; g_activity->context = ctx; g_activity->mGLSurfaceView = g_view;
  AndroidGLRender_onSurfaceCreated(g_view->glRenderer, HOST_GL10, NULL);
  AndroidGLRender_onSurfaceChanged(g_view->glRenderer, HOST_GL10, GS_W, GS_H);
  HP("fim boot_stage2");
  return true;
}

static void resize_common(void);
void TCB_resize(int scale) {
  if (!g_view) return;
  gles_soft_set_scale(scale);
  resize_common();
}
/* GPU: area logica com a proporcao da tela (como o AndroidGLRender original: largura = largura_real x 320 / altura_real).
 * O jogo Java ja trata tela larga (iScreenOffsetX / iScreenDrawOffsetX); assim o celular 20:9 enche a tela sem barras. */
void TCB_resize_wh(int w, int h) {
  if (!g_view) return;
  gles_soft_set_size(w, h);
  resize_common();
}
static void resize_common(void) {
  Display_configure(GS_W, GS_H, (float)GS_H / GS_BASE_H);
  UiOverlay_resize();
  GLES_init(GS_W, GS_H);                                        /* so reajusta viewport/scissor do backend */
  g_in.screenW = (float)GS_W; g_in.screenH = (float)GS_H; g_in.cx = g_in.screenW / 2; g_in.cy = g_in.screenH / 2;
  g_in.cursorSpeed = 6.f * (float)GS_H / GS_BASE_H;
  if (g_stage) return;                                          /* tela de mods: o jogo ainda nao existe (boot_stage2 usa o tamanho atual) */
  AndroidGLRender_onSurfaceChanged(g_view->glRenderer, HOST_GL10, GS_W, GS_H);
}

/* Mouse sem botao apertado: leva o cursor do controle junto, para o Z (botao A) tocar onde o mouse aponta. Fica invisivel ate o teclado ser usado. */
void TCB_pointer(float x, float y) {
  if (g_stage) return;
  static float px = -99.f, py = -99.f; WhiteBallController *b = Utility_whiteBall;
  if (!b || (fabsf(x - px) < 3.f && fabsf(y - py) < 3.f)) return;      /* tremida do mouse nao tira o cursor das setas do lugar */
  px = x; py = y; b->x = (int32_t)x; b->y = (int32_t)y; b->placed = true; b->use = false;
}
void TCB_touch_event(const void *me) { on_touch((const MotionEvent *)me, NULL); }
void TCB_touch(int action, float x, float y) {
  MotionEvent me = {0}; me.action = action; me.pointerCount = 1; me.x[0] = x; me.y[0] = y; me.source = 0x1002;
  on_touch(&me, NULL);
}

extern void tcb_test_frame(int frame);
void TCB_frame(bool hasTouch) {
  if (g_stage) {                                  /* tela de mods: so UI; com a escolha feita o jogo carrega e o proximo quadro e o jogo */
    if (tcb_mod_frame(&g_in, GS_W, GS_H)) {
      g_stage = 0;
      if (!boot_stage2()) { Log_e("boot", "boot depois da tela de mods falhou"); exit(1); }
    }
    return;
  }
  { static int fr; tcb_test_frame(fr++); }
  /* Sem toque real (controle): toque emulado so ate o jogo criar o cursor dele (como no PSP). */
  /* Teclado/controle viram toque ate o jogo criar o cursor dele (Utility_whiteBall: titulo e telas iniciais), tambem no PC com mouse
   * (hasTouch): sem isso o Z/X nao passam do titulo. */
  g_in.touchEmulation = (Utility_whiteBall == NULL) && !UiOverlay_active();   /* com dialogo aberto: so teclas/setas (sem cursor de mouse emulado, que roubava o foco) */
  PROF_BEGIN(PROF_INPUT); Input_poll(&g_in); PROF_END(PROF_INPUT);
  PROF_BEGIN(PROF_LOOPER); Looper_loopOnce(); PROF_END(PROF_LOOPER);
  GLES_beginFrame();
  PROF_BEGIN(PROF_ONDRAW); AndroidGLRender_onDrawFrame(g_view->glRenderer, HOST_GL10); PROF_END(PROF_ONDRAW);
  TCB_video_frame();
  UiOverlay_draw(g_in.cx, g_in.cy, (float)GS_H / GS_BASE_H, GS_W, GS_H, false);
  PROF_BEGIN(PROF_GLEND); GLES_endFrame(); PROF_END(PROF_GLEND);
  ap_prof_scan_tasks(); ap_prof_frame();
  J2C_str_frame_end();
}
void *TCB_manager(void);
void TCB_test_gamepad(void) {
  TCBManajer *t = (TCBManajer *)TCB_manager(); if (!t || !g_gw) return;
  TCBManajer_iControlType[0] = 1; TCBManajer_CreateGamepad(t, g_gw, 0);
}
void TCB_test_setstage(int n) {
  TCBManajer *t = (TCBManajer *)TCB_manager(); if (!t || !g_gw) return;
  TCBManajer_iBackNo = n; TCBManajer_LoadData[1] = n + 1; TCBManajer_LoadData[2] = n + 1; TCBManajer_SetLoad(t, g_gw, true);
}
void *TCB_manager(void) { return g_view && g_view->glRenderer ? (void *)g_view->glRenderer->tm : NULL; }
bool TCB_inBattle(void) {
  if (!g_view || !g_view->glRenderer) return false;
  TCBManajer *t = (TCBManajer *)g_view->glRenderer->tm; if (!t || !t->ChrGameData) return false;
  GameData *g = t->ChrGameData[1];
  return g && g->NAME && g->NAME[0] == 'b' && g->NAME[1] == 'a' && g->NAME[2] == 'c' && g->NAME[3] == 'k';
}
/* Duas telas (3DS): nos menus aparecem as duas; na luta, so a de baixo com o controle por toque (opcao do jogo) e so a de cima com o gamepad. */
int TCB_screens(void) { return !TCB_inBattle() ? 3 : TCBManajer_iControlType && TCBManajer_iControlType[TCBManajer_iPlayerNo] == 2 ? 2 : 1; }
/* Quadro so de UI (sem rodar o jogo): usado quando a thread do jogo espera um dialogo (ver ap_sleep_hook). */
void TCB_ui_frame(bool hasTouch) {
  if (!g_view) return;
  /* Esta funcao roda DENTRO de um quadro do jogo (o laco de espera esta no meio do onDrawFrame, com a lista do GU/backend aberta):
   * fecha esse quadro uma vez (GLES_endFrame), desenha os quadros de UI (begin/draw/end) e so reabre o quadro do jogo quando o dialogo fechou. */
  static bool outerClosed;
  if (!outerClosed) { GLES_endFrame(); outerClosed = true; }
  { extern void tcb_test_ui_frame(void); tcb_test_ui_frame(); }
  g_in.touchEmulation = false;   /* dialogo: so setas/botoes, sem cursor emulado */
  Input_poll(&g_in);
  Looper_loopOnce();
  GLES_beginFrame();
  UiOverlay_draw(g_in.cx, g_in.cy, (float)GS_H / GS_BASE_H, GS_W, GS_H, false);
  GLES_endFrame();
  J2C_str_frame_end();
  if (!ExtraModes_pauseGame) { GLES_beginFrame(); outerClosed = false; }   /* o jogo continua o quadro interrompido */
}
#endif
