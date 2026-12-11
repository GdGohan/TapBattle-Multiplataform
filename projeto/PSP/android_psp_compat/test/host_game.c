/* host_game.c — roda o jogo inteiro no PC (Linux) para depuracao.
 * Mesmo fluxo de src/game_main.c, mas com:
 *   - backend GL por software (rasteriza triangulos em um framebuffer 480x272)
 *   - capturas PPM em $HOST_SHOT_DIR (padrao ./shots) a cada $HOST_SHOT_EVERY quadros
 *   - $HOST_FRAMES quadros e sai (padrao 600)
 *   - $HOST_ROOT = pasta que faz o papel de ms0:/PSP/GAME/TCB (precisa de assets/)
 * Compilar com -m32 (o codigo traduzido assume ponteiros de 32 bits) e, de preferencia,
 * -fsanitize=address para achar os acessos invalidos com pilha. Ver Makefile.game_host. */
#ifndef __PSP__
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/stat.h>
#include <malloc.h>
#ifdef _WIN32
#include <io.h>
#include <direct.h>
#define mkdir(p, m) _mkdir(p)
#define mallinfo2() ((struct { size_t uordblks, hblkhd; }){ 0, 0 })
#endif
#include "android_psp.h"
#include "../src/gles_backend.h"
#include "j2c_all.h"
#include "ap_prof.h"

#include "../src/gles_soft.h"
#define FW GS_W
#define FH GS_H
#define fb gs_fb
const GLBackend *gles_backend_record(void) { return gles_backend_soft(); }

static void shot(const char *dir, int frame) {
  char path[512]; snprintf(path, sizeof path, "%s/f%05d.ppm", dir, frame);
  FILE *f = fopen(path, "wb"); if (!f) return;
  fprintf(f, "P6\n%d %d\n255\n", FW, FH);
  for (int i = 0; i < FW * FH; i++) { uint8_t p[3] = { fb[i] & 0xFF, (fb[i] >> 8) & 0xFF, (fb[i] >> 16) & 0xFF }; fwrite(p, 1, 3, f); }
  fclose(f);
}
static long nonblack(void) { long n = 0; for (int i = 0; i < FW * FH; i++) if (fb[i] & 0xFFFFFF) n++; return n; }
static int host_test_dac_dump(const char *dir) {
  char out_dir[512], out_path[640], text[1024] = {0};
  snprintf(out_dir, sizeof out_dir, "%s/dac-dump-test", dir);
  mkdir(out_dir, 0755);
  snprintf(out_path, sizeof out_path, "%s/000.dac.txt", out_dir);
  remove(out_path);
  /* DAC mínimo: 1 ANO, tabla en 8, entrada vacía (-1), sin MPTs. */
  int8_t dac[] = { 0, 0, 1, 0, 8, 0, 10, 0, -1, -1 };
  DacExtractor_process("char00.pac", "000", dac, 0, (int32_t)sizeof dac, 3, File_new(out_dir));
  FILE *f = fopen(out_path, "rb");
  if (!f) return 1;
  size_t n = fread(text, 1, sizeof(text) - 1, f);
  fclose(f);
  if (n == 0 || strstr(text, "DAC_ACT_ {") == NULL || strstr(text, "$ANO_0: {") == NULL) return 1;
  return 0;
}

/* lista de tarefas ativas (md) quando muda */
static char g_lastTasks[1024];
static void trace_tasks(int frame) {
  char buf[1024]; int n = 0; buf[0] = 0;
  int guard = 0;
  for (TCB *t = TCBManajer_tcbHead ? TCBManajer_tcbHead->next : NULL; t && guard < 64 && n < 1000; t = t->next, guard++)
    n += snprintf(buf + n, sizeof buf - n, "%d/%d ", t->md, t->lp);
  if (strcmp(buf, g_lastTasks)) { Log_ef("tasks", "f%d: %s", frame, buf); strcpy(g_lastTasks, buf); }
}

/* ---------------- copia de game_main.c ---------------- */
static GlobalWork *g_gw; static AndroidGLView *g_view; static touhouflowerstap *g_activity;
static void on_key(const KeyEvent *e, void *user) {
  (void)user; if (!g_activity || !e) return;
  if (UiOverlay_key(e)) return;
  if (e->action == KeyEvent_ACTION_DOWN) touhouflowerstap_onKeyDown(g_activity, e->keyCode, (KeyEvent *)e);
  else if (e->action == KeyEvent_ACTION_UP) touhouflowerstap_onKeyUp(g_activity, e->keyCode, (KeyEvent *)e);
}
static void on_touch(const MotionEvent *e, void *user) { (void)user; if (UiOverlay_touch(e, (float)GS_W / GS_BASE_W)) return; if (g_view && e) AndroidGLView_onTouchEvent(g_view, (MotionEvent *)e); }
/* HOST_UI_TEST=quadro: abre um AlertDialog de teste (sobreposicao de UI): o clique de cada botao vai para o log. */
static void ui_test_click(Dialog *d, int which, void *u) { (void)d; Log_ef("uitest", "clique botao %d (%s)", which, (const char *)u); }
static void ui_test(int f) {
  { const char *n = getenv("HOST_NET_TEST");                   /* HOST_NET_TEST=quadro: abre a tela de multiplayer (WifiSearch) e loga o resultado */
    if (n && atoi(n) == f) AndroidGLView_BluetoothStart(g_view);
    { const char *st = getenv("HOST_STORY_TEST"); if (st && atoi(st) == f) StoryMode_showMenuSagas(0, 0); if (st && f > atoi(st) && f % 30 == 0) Log_ef("storytest", "f%d dialogs=%d visible=%d pause=%d", f, UiRoot_dialogCount(UiOverlay_root()), (int)StoryMode_isVisible, (int)StoryMode_pauseGame); }
    { const char *mm = getenv("HOST_MUSIC_TEST"); if (mm && atoi(mm) == f) MusicMenu_show(Utility_activ, "", 1.0f, NULL); }
    if (n && f > atoi(n) && f % 60 == 0) Log_ef("nettest", "f%d iBluetoothOK=%d dialogs=%d", f, g_gw->iBluetoothOK, UiRoot_dialogCount(UiOverlay_root())); }
  const char *e = getenv("HOST_UI_TEST"); if (!e || atoi(e) != f) return;
  AlertDialogBuilder *b = AlertDialogBuilder_new(NULL); AlertDialogBuilder_setTitle(b, "Select Role");
  AlertDialogBuilder_setPositiveButton(b, "LAN", ui_test_click, "LAN"); AlertDialogBuilder_setNegativeButton(b, "Cancel", ui_test_click, "Cancel");
  AlertDialogBuilder_show(b); Toast_show(Toast_makeText(NULL, "Your device IP: 192.168.0.10", 1));
}
static void on_motion(const MotionEvent *e, void *user) { (void)user; if (UiOverlay_active() && !UiRoot_keysPass(UiOverlay_root())) return; if (g_activity && e) touhouflowerstap_onGenericMotionEvent(g_activity, (MotionEvent *)e); }

/* Toque por script (so o harness): HOST_TAP="1500:330:163;1700:240:136:20" = quadro:x:y[:duracao em quadros] (tela 480x272; padrao 3 quadros). */
typedef struct { int f, x, y, hold; } TapStep;
static TapStep g_taps[64]; static int g_ntaps = -1;
static void taps_parse(void) {
  g_ntaps = 0; const char *e = getenv("HOST_TAP"); if (!e) return;
  char buf[2048]; snprintf(buf, sizeof buf, "%s", e); char *sv = NULL;
  for (char *st = strtok_r(buf, ";", &sv); st && g_ntaps < 64; st = strtok_r(NULL, ";", &sv)) {
    TapStep t = { 0, 0, 0, 3 }; if (sscanf(st, "%d:%d:%d:%d", &t.f, &t.x, &t.y, &t.hold) >= 3) g_taps[g_ntaps++] = t;
  }
}
static void taps_fire(int frame) {
  if (g_ntaps < 0) taps_parse();
  for (int i = 0; i < g_ntaps; i++) {
    int act = -1; TapStep *t = &g_taps[i];
    if (frame == t->f) act = MotionEvent_ACTION_DOWN; else if (frame == t->f + t->hold) act = MotionEvent_ACTION_UP;
    if (act < 0) continue;
    MotionEvent me; memset(&me, 0, sizeof me); me.action = act; me.pointerCount = 1; me.x[0] = (float)t->x; me.y[0] = (float)t->y; me.source = 0x1002;
    on_touch(&me, NULL);
  }
}
#ifdef HOST_WINDOW
#include "win_layer.h"
#endif
/* HOST_WATCHDOG=N: se nenhum quadro terminar em N segundos, para no depurador (rodar dentro do gdb e ler
 * "thread apply all bt") ou, fora dele, aborta. Para achar travamentos. */
static volatile int g_wdFrame;
static void watchdog(void *arg) {
  int secs = (int)(intptr_t)arg, last = -1, still = 0;
  for (;;) {
    ap_plat_sleep_ms(1000);
    if (g_wdFrame != last) { last = g_wdFrame; still = 0; continue; }
    if (++still >= secs) {
      fprintf(stderr, "[host] watchdog: quadro %d parado ha %d s\n", last, still); fflush(stderr);
#if defined(__i386__) || defined(__x86_64__)
      __asm__ volatile("int3");
#else
      abort();
#endif
      still = 0;
    }
  }
}
int main(void) {
  const char *root = getenv("HOST_ROOT") ? getenv("HOST_ROOT") : "./ms0";
#ifdef HOST_WINDOW
#ifdef _WIN32
  { char exe[MAX_PATH]; DWORD n = GetModuleFileNameA(NULL, exe, MAX_PATH);   /* atalho/duplo clique: assets/ fica ao lado do .exe */
    if (n > 0 && n < MAX_PATH) { char *sl = strrchr(exe, '\\'); if (sl) { *sl = 0; SetCurrentDirectoryA(exe); } } }
#endif
  if (!getenv("HOST_ROOT")) root = ".";                      /* assets/ ao lado do .exe */
#endif
  const char *shots = getenv("HOST_SHOT_DIR") ? getenv("HOST_SHOT_DIR") : "./shots";
  int frames = getenv("HOST_FRAMES") ? atoi(getenv("HOST_FRAMES")) : 600;
#ifdef HOST_WINDOW
  if (!getenv("HOST_FRAMES")) frames = 0x7fffffff;
#endif
  int every = getenv("HOST_SHOT_EVERY") ? atoi(getenv("HOST_SHOT_EVERY")) : 60;
#ifdef HOST_WINDOW
  if (!getenv("HOST_SHOT_EVERY")) every = 0;
#endif
#ifndef HOST_WINDOW
  mkdir(shots, 0755);
#endif
  g_gl_backend = gles_backend_record();
  if (!AndroidPSP_init()) return 1;
  /* Fonte com japones (os textos do jogo sao Shift_JIS): font.ttf na pasta do jogo. */
  Typeface_loadDefaultFrom(root);
  J2C_str_set_main_thread();
  j2c_clinit_all();
  if (getenv("HOST_TEST_DAC_DUMP")) {
    int rc = host_test_dac_dump(shots);
    fprintf(stderr, "HOST_TEST_DAC_DUMP: %s\n", rc ? "FAIL" : "PASS");
    return rc;
  }
  if (getenv("HOST_TEST_COMPILER_INIT")) {
    Compiler *probe = Compiler_new();
    ByteArrayOutputStream *encoded = ByteArrayOutputStream_new();
    BinBuilder_writeIntLE(encoded, 0x12345678);
    BinBuilder_writeShortBE(encoded, 0x1234);
    BinBuilder_writeShortLE(encoded, 0x5678);
    uint8_t *bytes = ByteArrayOutputStream_toByteArray(encoded);
    bool ok = probe && probe->data && J2C_ALEN(probe->data) == 4 &&
              probe->sound && J2C_ALEN(probe->sound) == 30 &&
              probe->imageList && probe->models && bytes && J2C_ALEN(bytes) == 8 &&
              bytes[0] == 0x78 && bytes[1] == 0x56 && bytes[2] == 0x34 && bytes[3] == 0x12 &&
              bytes[4] == 0x12 && bytes[5] == 0x34 && bytes[6] == 0x78 && bytes[7] == 0x56;
    fprintf(stderr, "HOST_TEST_COMPILER_INIT: %s\n", ok ? "PASS" : "FAIL");
    return ok ? 0 : 2;
  }
  Display_configure(GS_W, GS_H, (float)GS_W / GS_BASE_W);
  if (!GLES_init(480, 272)) { Log_e("game", "GLES_init falhou"); return 1; }
  Context *ctx = Context_new(root, "com.gdgohan.tapbattle");
  /* TCB_MOD=<pasta em Mods/> ativa o mod como o game_boot.c faz no jogo (vazio = base) */
  { const char *m = getenv("TCB_MOD"); if (m) { ModLoader_activate(ctx, m); ModLoader_chosen = true; } }
  g_activity = touhouflowerstap_new();
  g_gw = GlobalWork_new(); g_gw->context = ctx;
  if (getenv("HOST_LOCALE")) g_gw->iLocale = atoi(getenv("HOST_LOCALE"));
  /* HOST_ONLINE=1: mostra o dialogo de descarga original (util para ver texto japones na tela) */
  if (getenv("HOST_ONLINE")) TCBManajer_pspOffline = false;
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
  if (TCBManajer_TapXPos == NULL) TCBManajer_TapXPos = J2C_NEWARR(int32_t, 5);
  if (TCBManajer_TapYPos == NULL) TCBManajer_TapYPos = J2C_NEWARR(int32_t, 5);
  if (TCBManajer_TapPullXPos == NULL) TCBManajer_TapPullXPos = J2C_NEWARR(int32_t, 5);
  if (TCBManajer_TapPullYPos == NULL) TCBManajer_TapPullYPos = J2C_NEWARR(int32_t, 5);
  if (TCBManajer_TapType == NULL) TCBManajer_TapType = J2C_NEWARR(int32_t, 5);
  if (TCBManajer_TouchesStatus == NULL) TCBManajer_TouchesStatus = J2C_NEWARR(int32_t, 5);
  if (TCBManajer_TouchesXPos == NULL) TCBManajer_TouchesXPos = J2C_NEWARR(int32_t, 5);
  if (TCBManajer_TouchesYPos == NULL) TCBManajer_TouchesYPos = J2C_NEWARR(int32_t, 5);
  if (TCBManajer_TouchesXPosGame == NULL) TCBManajer_TouchesXPosGame = J2C_NEWARR(int32_t, 5);
  if (TCBManajer_TouchesYPosGame == NULL) TCBManajer_TouchesYPosGame = J2C_NEWARR(int32_t, 5);
  if (TCBManajer__screenoffect_frame == NULL) TCBManajer__screenoffect_frame = J2C_NEWARR(int32_t, 6);
  if (TCBManajer__screeneffect == NULL) TCBManajer__screeneffect = J2C_NEWARR(int32_t, 6);
  /* Parte essencial de touhouflowerstap.onCreate (ConfigData, arrays por personagem). */
  touhouflowerstap_pspCreate(g_activity);
  if (TCBManajer_CreatedAct == NULL) TCBManajer_CreatedAct = J2C_NEWARR(int32_t, 31);
  if (TCBManajer_LoadFilter == NULL) TCBManajer_LoadFilter = J2C_NEWARR(int32_t, 31);
  if (TCBManajer_iReqSEBuf == NULL) TCBManajer_iReqSEBuf = J2C_NEWARR(int32_t, 5);
  Log_e("boot", "before TCBManajer_Init");
  TCBManajer_Init((TCBManajer *)g_view->glRenderer->tm, g_gw);
  Log_e("boot", "after TCBManajer_Init");
  if (getenv("HOST_AUDIO_TEST")) {            /* valida as correcoes de audio com as funcoes reais do jogo */
    int bad = 0;
    #define CHK(c, msg) do { if (!(c)) { printf("[AUDIO-TEST] FALHOU: %s\n", msg); bad++; } else printf("[AUDIO-TEST] ok: %s\n", msg); } while (0)
    CHK(!strcmp(Utility_InttoString(3, 7), "007"), "InttoString(3,7)==007");
    CHK(!strcmp(Utility_InttoString(2, 0), "00"), "InttoString(2,0)==00");
    CHK(!strcmp(Utility_InttoString(2, -5), "-05"), "InttoString(2,-5)==-05");
    CHK(!strcmp(Utility_InttoString(2, 123), "123"), "InttoString(2,123)==123 (nao trunca)");
    SoundEffect *se = SoundEffect_new();
    CHK(SoundEffect_load(se, ctx, "se_003") == 3, "SoundEffect_load(se_003)==3");
    CHK(SoundEffect_load(se, ctx, "se_000") == 0, "SoundEffect_load(se_000)==0 (id 0)");
    CHK(SoundEffect_load(se, ctx, "se_999") == -1, "SoundEffect_load(inexistente)==-1");
    CHK(se->soundPool != NULL && J2CMap_has(se->soundPoolMap, (const void *)(intptr_t)3), "soundPoolMap tem o id 3");
    SoundEffect_playSE(se, 3, 1.0f);
    short buf[2048 * 2]; int peak = 0;
    for (int k = 0; k < 10; k++) { Audio_render(buf, 2048); for (int n = 0; n < 4096; n++) { int a = buf[n] < 0 ? -buf[n] : buf[n]; if (a > peak) peak = a; } }
    printf("[AUDIO-TEST] pico do SE: %d\n", peak); CHK(peak > 200, "SE audivel no mixer");
    SoundEffect_playBgm(se, ctx, "bgm_00", 1.0f, true);
    CHK(MediaPlayer_isPlaying(se->mp), "BGM bgm_00 tocando");
    peak = 0; for (int k = 0; k < 40; k++) { Audio_render(buf, 2048); for (int n = 0; n < 4096; n++) { int a = buf[n] < 0 ? -buf[n] : buf[n]; if (a > peak) peak = a; } }
    printf("[AUDIO-TEST] pico da BGM: %d\n", peak); CHK(peak > 200, "BGM audivel no mixer");
    printf("[AUDIO-TEST] %s\n", bad ? "RESULTADO: FALHAS" : "RESULTADO: TUDO OK"); return bad ? 1 : 0;
  }
  AndroidGLView_setGlobalWork(g_view, g_gw);
  g_activity->gw = g_gw; g_activity->context = ctx; g_activity->mGLSurfaceView = g_view;
  InputDispatcher input; Input_init(&input, 480, 272);
  input.touchEmulation = true; input.onKey = on_key; input.onTouch = on_touch;
  input.onGenericMotion = on_motion;
  bool psp_input = !ap_plat_has_touch();                       /* HOST_NO_TOUCH=1: mesma entrada do PSP (game_main.c) */
  AndroidGLRender_onSurfaceCreated(g_view->glRenderer, NULL, NULL);
  AndroidGLRender_onSurfaceChanged(g_view->glRenderer, NULL, 480, 272);
#ifdef HOST_WINDOW
  if (!win_open(getenv("HOST_SCALE") ? atoi(getenv("HOST_SCALE")) : 0)) { Log_e("win", "nao abriu a janela"); return 1; }
  CreateThread(NULL, 0, audio_thr, NULL, 0, NULL);
  LARGE_INTEGER qf, qn, qlast; QueryPerformanceFrequency(&qf); QueryPerformanceCounter(&qlast); int fpsN = 0; LARGE_INTEGER qfps = qlast;
#endif
  if (getenv("HOST_WATCHDOG")) ap_plat_thread_start(watchdog, (void *)(intptr_t)atoi(getenv("HOST_WATCHDOG")), 0);
  for (int f = 0; f < frames; f++) {
    g_wdFrame = f;
    long d0 = g_draws, t0 = g_tris;
    if (getenv("HOST_MEMSTAT") && every > 0 && (f % every) == 0) J2C_mem_report("quadro");
    g_traceThisFrame = getenv("HOST_TRACE_GL") && atoi(getenv("HOST_TRACE_GL")) == f;
#ifdef HOST_WINDOW
    win_pump(); if (g_quit) break;
    while (g_tqt != g_tqh) { WinTouch t = g_tq[g_tqt]; g_tqt = (g_tqt + 1) & 127; MotionEvent me; memset(&me, 0, sizeof me); me.action = t.action; me.pointerCount = 1; me.x[0] = t.x; me.y[0] = t.y; me.source = 0x1002; on_touch(&me, NULL); }
#endif
    taps_fire(f);
    if (psp_input) input.touchEmulation = (Utility_whiteBall == NULL || UiOverlay_active());
    if (f == 0 && getenv("HOST_OSK")) ap_plat_osk_test_text(getenv("HOST_OSK"));      /* texto que o teclado (OSK) devolve ao EditText */
    ui_test(f);
    PROF_BEGIN(PROF_INPUT); Input_poll(&input); PROF_END(PROF_INPUT);
    PROF_BEGIN(PROF_LOOPER); Looper_loopOnce(); PROF_END(PROF_LOOPER);
    if (getenv("HOST_TRACE_TAP") && g_ntaps > 0) for (int i = 0; i < g_ntaps; i++) if (f >= g_taps[i].f - 1 && f <= g_taps[i].f + g_taps[i].hold + 2)
      Log_ef("tap", "f%d status=%d x=%d y=%d game=%d,%d fscale=%.3f offx=%d", f, TCBManajer_TouchesStatus[0], TCBManajer_TouchesXPos[0], TCBManajer_TouchesYPos[0], g_gw->keyData ? g_gw->keyData->BaseX[0] : -1, g_gw->keyData ? g_gw->keyData->BaseY[0] : -1, g_gw->fScreenScale, g_gw->iScreenOffsetX);
    { static int ta = -2, tb = -2; if (ta == -2) { ta = tb = -1; const char *r = getenv("HOST_TRACE_TOUCH"); if (r) sscanf(r, "%d-%d", &ta, &tb); }
      if (f >= ta && f <= tb && g_gw->keyData)
        Log_ef("touch", "f%d A=%d status0=%d xy0=%d,%d kd: id0=%d begin0=%d X0=%d Y0=%d space0=%d", f, GamepadInput_held(Utility_gamepad, KeyEvent_KEYCODE_BUTTON_A),
               TCBManajer_TouchesStatus[0], TCBManajer_TouchesXPos[0], TCBManajer_TouchesYPos[0], g_gw->keyData->ID[0], g_gw->keyData->BeginTouch[0], g_gw->keyData->X[0], g_gw->keyData->Y[0], g_gw->keyData->Space[0]); }
    GLES_beginFrame();
    PROF_BEGIN(PROF_ONDRAW); AndroidGLRender_onDrawFrame(g_view->glRenderer, NULL); PROF_END(PROF_ONDRAW);
    if (getenv("HOST_TRACE_TAP") && g_ntaps > 0 && f >= g_taps[0].f - 1 && f <= g_taps[0].f + 3)
      Log_ef("tap", "pos-draw f%d status=%d x=%d y=%d wb=%p kdX0=%d id0=%d begin0=%d", f, TCBManajer_TouchesStatus[0], TCBManajer_TouchesXPos[0], TCBManajer_TouchesYPos[0], (void *)Utility_whiteBall, g_gw->keyData->X[0], g_gw->keyData->ID[0], g_gw->keyData->BeginTouch[0]);
    UiOverlay_draw(input.cx, input.cy, (float)GS_W / GS_BASE_W, GS_W, GS_H, psp_input);
    PROF_BEGIN(PROF_GLEND); GLES_endFrame(); PROF_END(PROF_GLEND);
    ap_prof_scan_tasks(); ap_prof_frame();
    trace_tasks(f);
    J2C_str_frame_end();
#ifdef HOST_WINDOW
    win_present(fb);
    QueryPerformanceCounter(&qn);
    { double el = (double)(qn.QuadPart - qlast.QuadPart) * 1000.0 / qf.QuadPart; if (el < 16.6) { Sleep((DWORD)(16.6 - el)); QueryPerformanceCounter(&qn); } qlast = qn; }
    fpsN++; { double e2 = (double)(qn.QuadPart - qfps.QuadPart) / qf.QuadPart; if (e2 >= 1.0) { char t[64]; snprintf(t, sizeof t, "TCB (PC) - %.1f fps", fpsN / e2); SetWindowTextA(g_hwnd, t); fpsN = 0; qfps = qn; } }
#endif
    if (getenv("HOST_TRACE_STATE") && every > 0 && (f % every) == 0) {
      TCBManajer *tm = (TCBManajer *)g_view->glRenderer->tm; int act = 0; char ob[400]; int k = 0; ob[0] = 0;
      for (int i = 0; tm && tm->ObjStock && i < (int)J2C_ALEN(tm->ObjStock); i++) { ObjReq *o = tm->ObjStock[i]; if (o && o->wActFlag) { act++; if (k < 360) k += snprintf(ob + k, sizeof ob - k, "[t%d a%d img%d f%x %d,%d]", o->acttype, o->ano, o->img, o->wActFlag, o->x >> 16, o->y >> 16); } }
      Log_ef("state", "f%d fade=%d black=%d skip=%d loading=%d objs=%d %s", f, TCBManajer_iFade, TCBManajer_bBlackOut, TCBManajer_bDrawSkip, TCBManajer_bDrawLoading, act, ob);
    }
    if (every > 0 && (f % every) == 0) {
      shot(shots, f);
      if (f == every) Log_ef("screen", "fScreenScale=%.3f gameScale=%.3f base=%dx%d scal=%dx%d off=%d,%d drawOff=%d,%d xy=%d,%d", g_gw->fScreenScale, g_gw->fScreenGameScale,
             g_gw->iScreenBaseWidth, g_gw->iScreenBaseHeight, g_gw->iScreenScalWidth, g_gw->iScreenScalHeight, g_gw->iScreenOffsetX, g_gw->iScreenOffsetY,
             g_gw->iScreenDrawOffsetX, g_gw->iScreenDrawOffsetY, g_gw->iScreenX, g_gw->iScreenY);
      if (Utility_whiteBall) Log_ef("cursor", "f%d useM=%d bPause=%d use=%d xy=%d,%d png=%d created=%d tex=%dx%d", f, Utility_useM, TCBManajer_bPause,
             Utility_whiteBall->use, Utility_whiteBall->x, Utility_whiteBall->y, (int)J2C_ALEN(Utility_whiteBall->data), Utility_whiteBall->created,
             Utility_whiteBall->ballTexture ? AndroidGLTexture_GetWidth(Utility_whiteBall->ballTexture) : -1, Utility_whiteBall->ballTexture ? AndroidGLTexture_GetHeight(Utility_whiteBall->ballTexture) : -1);
      Log_ef("host", "frame %d psp_equiv=%dKB (tex4444=%zuKB, transparentes=%zuKB, T8-ok=%zuKB) heap=%dKB texs=%ld draws=%ld tris=%ld nonblack=%ld md=%d", f, (int)(((mallinfo2().uordblks + mallinfo2().hblkhd) - g_hostTexBytes + g_pspTexBytes) >> 10), g_pspTexBytes >> 10, g_blank >> 10, g_t8 >> 10, (int)((mallinfo2().uordblks + mallinfo2().hblkhd) >> 10), g_texn, g_draws - d0, g_tris - t0, nonblack(),
             TCBManajer_tcbHead && TCBManajer_tcbHead->next ? TCBManajer_tcbHead->next->md : -999);
    }
  }
#ifndef HOST_WINDOW
  shot(shots, frames);
#endif
  Log_ef("host", "fim: %d quadros, draws=%ld tris=%ld", frames, g_draws, g_tris);
  return 0;
}
#endif
