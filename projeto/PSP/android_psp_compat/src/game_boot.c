/* game_boot.c - inicializacao e quadro do jogo traduzido, comuns as plataformas nao-PSP (SDL2 e outras).
 * Mesmo fluxo de src/game_main.c (PSP) e test/host_game.c (harness): equivale ao touhouflowerstap.onCreate
 * + AndroidGLRender.onSurfaceCreated/onDrawFrame do Android. */
#ifndef __PSP__
#include <stdlib.h>
#include "android_psp.h"
#include "j2c_all.h"
#include "ap_prof.h"
#include "game_boot.h"
extern void TCB_video_frame(void);

static GlobalWork *g_gw;
static AndroidGLView *g_view;
static touhouflowerstap *g_activity;
static InputDispatcher g_in;

static void on_key(const KeyEvent *e, void *user) {
  (void)user; if (!g_activity || !e) return;
  if (e->action == KeyEvent_ACTION_DOWN) touhouflowerstap_onKeyDown(g_activity, e->keyCode, (KeyEvent *)e);
  else if (e->action == KeyEvent_ACTION_UP) touhouflowerstap_onKeyUp(g_activity, e->keyCode, (KeyEvent *)e);
}
static void on_touch(const MotionEvent *e, void *user) { (void)user; if (g_view && e) AndroidGLView_onTouchEvent(g_view, (MotionEvent *)e); }
static void on_motion(const MotionEvent *e, void *user) { (void)user; if (g_activity && e) touhouflowerstap_onGenericMotionEvent(g_activity, (MotionEvent *)e); }

#define ARR(v, n) do { if ((v) == NULL) (v) = J2C_NEWARR(int32_t, (n)); } while (0)

bool TCB_boot(const char *root) {
  J2C_str_set_main_thread();
  Typeface_loadDefaultFrom(root);          /* font.ttf (japones) na pasta do jogo */
  j2c_clinit_all();
  Display_configure(480, 272, 1.0f);
  if (!GLES_init(480, 272)) { Log_e("boot", "GLES_init falhou"); return false; }
  Context *ctx = Context_new(root, "com.gdgohan.tapbattle");
  g_activity = touhouflowerstap_new();
  g_gw = GlobalWork_new(); g_gw->context = ctx;
  g_view = AndroidGLView_new(ctx);
  Utility_activ = ctx; AndroidData_assets = true; AndroidData_Android14 = true;
  Utility_SetGlobalWork(g_gw);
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
  touhouflowerstap_pspCreate(g_activity);
  ARR(TCBManajer_CreatedAct, 31); ARR(TCBManajer_LoadFilter, 31); ARR(TCBManajer_iReqSEBuf, 5);
  if (!TCBManajer_Init((TCBManajer *)g_view->glRenderer->tm, g_gw)) { Log_e("boot", "TCBManajer_Init falhou (gamedata.pac/text00.pac)"); return false; }
  AndroidGLView_setGlobalWork(g_view, g_gw);
  g_activity->gw = g_gw; g_activity->context = ctx; g_activity->mGLSurfaceView = g_view;
  Input_init(&g_in, 480, 272);
  g_in.onKey = on_key; g_in.onTouch = on_touch; g_in.onGenericMotion = on_motion;
  AndroidGLRender_onSurfaceCreated(g_view->glRenderer, NULL, NULL);
  AndroidGLRender_onSurfaceChanged(g_view->glRenderer, NULL, 480, 272);
  return true;
}

void TCB_touch(int action, float x, float y) {
  MotionEvent me = {0}; me.action = action; me.pointerCount = 1; me.x[0] = x; me.y[0] = y; me.source = 0x1002;
  on_touch(&me, NULL);
}

void TCB_frame(bool hasTouch) {
  /* Sem toque real (controle): toque emulado so ate o jogo criar o cursor dele (como no PSP). */
  g_in.touchEmulation = !hasTouch && Utility_whiteBall == NULL;
  PROF_BEGIN(PROF_INPUT); Input_poll(&g_in); PROF_END(PROF_INPUT);
  PROF_BEGIN(PROF_LOOPER); Looper_loopOnce(); PROF_END(PROF_LOOPER);
  GLES_beginFrame();
  PROF_BEGIN(PROF_ONDRAW); AndroidGLRender_onDrawFrame(g_view->glRenderer, NULL); PROF_END(PROF_ONDRAW);
  TCB_video_frame();
  PROF_BEGIN(PROF_GLEND); GLES_endFrame(); PROF_END(PROF_GLEND);
  ap_prof_scan_tasks(); ap_prof_frame();
  J2C_str_frame_end();
}
#endif
