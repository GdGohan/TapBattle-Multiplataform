#ifdef __PSP__
#include <pspkernel.h>
#include <pspiofilemgr.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mod_boot.h"
#include "android_psp.h"
#include "j2c_all.h"
#include "ap_prof.h"

PSP_MODULE_INFO("TCB PSP", PSP_MODULE_USER, 1, 0);
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(-2048);

extern void ap_plat_log_tick(void);
extern void TCB_video_frame(void);
static GlobalWork *g_gw;
static AndroidGLView *g_view;
/* ES 1.1 (TCB_GLES1): o jogo recebe o proprio GL10 e desiste (textura/desenho) se for NULL; token nao nulo com __cls = 0. */
static int32_t g_gl10_token[4];
#define HOST_GL10 ((GL10 *)&g_gl10_token)
static touhouflowerstap *g_activity;
static bool g_modMenu;   /* tela de mods aberta: o jogo ainda nao carregou, so a UI recebe entrada */

static void on_key(const KeyEvent *e, void *user) {
    (void)user;
    if (!g_activity || !e) return;
    if (UiOverlay_key(e)) return;                       /* dialogo/toast da UI do Android aberto */
    if (g_modMenu) return;
    if (e->action == KeyEvent_ACTION_DOWN)
        touhouflowerstap_onKeyDown(g_activity, e->keyCode, (KeyEvent *)e);
    else if (e->action == KeyEvent_ACTION_UP)
        touhouflowerstap_onKeyUp(g_activity, e->keyCode, (KeyEvent *)e);
}

static void on_touch(const MotionEvent *e, void *user) {
    (void)user;
    if (UiOverlay_touch(e, 1.f)) return;
    if (!g_modMenu && g_view && e) AndroidGLView_onTouchEvent(g_view, (MotionEvent *)e);
}

/* Analogico/direcional como joystick Android (SOURCE_JOYSTICK): alimenta o GamepadInput do jogo,
 * que move o cursor dos menus (WhiteBallController). */
static void on_motion(const MotionEvent *e, void *user) {
    (void)user;
    if (g_modMenu) return;
    if (UiOverlay_active() && !UiRoot_keysPass(UiOverlay_root())) return;    /* a UI do Android esta em primeiro plano */
    if (g_activity && e) touhouflowerstap_onGenericMotionEvent(g_activity, (MotionEvent *)e);
}

static bool dir_exists(const char *p) { SceUID d = sceIoDopen(p); if (d < 0) return false; sceIoDclose(d); return true; }
static bool file_exists(const char *p) { SceIoStat st; return sceIoGetstat(p, &st) >= 0; }

/* Pasta do jogo = pasta do EBOOT.PBP (argv[0]) quando ela tem assets/: funciona com outro nome em PSP/GAME/ e no
 * PPSSPP com o EBOOT aberto fora do memstick (la o argv[0] e "umd0:/EBOOT.PBP"). Senao, ms0:/PSP/GAME/TCB. */
static void pick_game_root(int argc, char **argv) {
    char dir[256], a[300];
    if (argc > 0 && argv && argv[0] && strchr(argv[0], ':')) {
        snprintf(dir, sizeof dir, "%s", argv[0]);
        char *s = strrchr(dir, '/');
        if (s) *s = 0; else { s = strchr(dir, ':'); if (s) s[1] = 0; }
        size_t n = strlen(dir); if (n > 1 && dir[n - 1] == '/') dir[n - 1] = 0;
        snprintf(a, sizeof a, "%s/assets", dir);
        if (dir_exists(a)) ap_plat_set_game_root(dir);
    }
    Log_ef("boot", "EBOOT: %s | pasta do jogo: %s", (argc > 0 && argv && argv[0]) ? argv[0] : "?", ap_plat_game_root());
}

/* Dados obrigatorios: sem eles o jogo le estruturas vazias (no PPSSPP: "Invalid Memory Access" em InitTicket). */
static void check_game_data(const char *root) {
    static const char *const need[] = { "assets/gamedata.pac", "assets/text00.pac" };
    char p[300], msg[700]; int miss = 0; msg[0] = 0;
    for (size_t i = 0; i < sizeof need / sizeof *need; i++) {
        snprintf(p, sizeof p, "%s/%s", root, need[i]);
        if (!file_exists(p)) { size_t k = strlen(msg); snprintf(msg + k, sizeof msg - k, "   %s\n", need[i]); miss++; }
    }
    if (!miss) return;
    char full[1100];
    snprintf(full, sizeof full, " Dados do jogo nao encontrados em\n   %s/\n\n Faltando:\n%s\n"
             " Copie a pasta assets/ e o font.ttf para a mesma pasta\n do EBOOT.PBP (ex.: ms0:/PSP/GAME/TCB/).", root, msg);
    ap_plat_fatal(full);
}

static InputDispatcher *g_pumpIn;
/* Thread_sleep na thread principal enquanto o jogo espera um dialogo (ExtraModes_pauseGame): sem isso o laco de espera trava (UI e jogo sao a mesma thread). */
static void ui_pump(void) {
    static bool in, outerClosed; if (in || !ExtraModes_pauseGame || !g_pumpIn) return; in = true;
    if (!outerClosed) { Log_i("ui", "dialogo aberto: pausando o quadro do jogo"); GLES_endFrame(); outerClosed = true; }   /* fecha a lista do GU aberta pelo quadro do jogo */
    g_pumpIn->touchEmulation = false; Input_poll(g_pumpIn); Looper_loopOnce();
    GLES_beginFrame(); UiOverlay_draw(g_pumpIn->cx, g_pumpIn->cy, 1.f, 480, 272, false); GLES_endFrame();
    J2C_str_frame_end();
    if (!ExtraModes_pauseGame) { GLES_beginFrame(); outerClosed = false; }   /* o jogo continua o quadro interrompido */
    in = false;
}
extern void (*ap_sleep_hook)(void);

int main(int argc, char **argv) {
    (void)Thread_isMain();   /* fixa a thread do jogo como "principal" antes de qualquer outra thread (audio/rede) chamar Thread_isMain: o ui_pump depende disso */
    if (!AndroidPSP_init()) { sceKernelExitGame(); return 1; }
    pick_game_root(argc, argv);
    const char *root = ap_plat_game_root();
    check_game_data(root);           /* antes do GU: ap_plat_fatal usa a tela de depuracao */
    /* Java executa os inicializadores estáticos antes de qualquer construtor.
     * Controller__clinit zera o singleton; Controller_new o recria depois. */
    /* Fonte com japones (os textos do jogo sao Shift_JIS): font.ttf na pasta do jogo. */
    Typeface_loadDefaultFrom(root);
    J2C_str_set_main_thread();       /* arena de Strings temporarias desta thread (j2c_strings.c) */
    j2c_clinit_all();
    Display_configure(480, 272, 1.0f);
    if (!GLES_init(480, 272)) { Log_e("game", "GLES_init falhou"); sceKernelExitGame(); return 1; }

    Context *ctx = Context_new(root, "com.gdgohan.tapbattle");
    g_activity = touhouflowerstap_new();
    g_gw = GlobalWork_new();
    g_gw->context = ctx;
    g_view = AndroidGLView_new(ctx);
    /* PSP equivalent of the Android activity's essential onCreate state. */
    Utility_activ = ctx;
    /* No PSP, os dados empacotados vivem em Context/assets. */
    AndroidData_assets = true;
    AndroidData_Android14 = true;
    Utility_SetGlobalWork(g_gw);
    /* Estado global usado por Utility_getBytes/AssetManager no boot PSP. */
    if (Utility_bo == NULL) Utility_bo = ByteArrayOutputStream_new();
    if (Utility_arr == NULL) Utility_arr = J2C_NEWARR(int8_t, 1024);
    if (Utility_gamepad == NULL) Utility_gamepad = GamepadInput_new();
    if (Utility_activeThisFrame == NULL) Utility_activeThisFrame = J2CList_new();
    if (Utility_activeLastFrame == NULL) Utility_activeLastFrame = J2CList_new();
    if (Utility_GIFtex == NULL) Utility_GIFtex = J2CList_new();
    Graphics2D_Init(Graphics2D_getInstance());
    /* The Java class initializer for TCBManajer is not present on PSP. */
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
    /* Carregador de mods (java/ModLoader.java): so aparece se existir Mods/<nome>/; roda antes de o jogo ler qualquer dado. */
    if (!tcb_mod_begin(ctx)) {
        InputDispatcher mi; Input_init(&mi, 480, 272);
        mi.onKey = on_key; mi.onTouch = on_touch; mi.onGenericMotion = on_motion;
        g_modMenu = true;
        while (!tcb_mod_frame(&mi, 480, 272)) { }
        g_modMenu = false;
    }
    /* Parte essencial de touhouflowerstap.onCreate (ConfigData, arrays por personagem). */
    touhouflowerstap_pspCreate(g_activity);
    if (TCBManajer_CreatedAct == NULL) TCBManajer_CreatedAct = J2C_NEWARR(int32_t, 31);
    if (TCBManajer_LoadFilter == NULL) TCBManajer_LoadFilter = J2C_NEWARR(int32_t, 31);
    if (TCBManajer_iReqSEBuf == NULL) TCBManajer_iReqSEBuf = J2C_NEWARR(int32_t, 5);
    Log_e("boot", "before TCBManajer_Init");
    if (!TCBManajer_Init((TCBManajer *)g_view->glRenderer->tm, g_gw)) {
        GLES_shutdown();             /* libera o GU para a tela de depuracao */
        ap_plat_fatal(" Falha ao carregar os dados do jogo (assets/gamedata.pac,\n text00.pac). Arquivos corrompidos ou memoria insuficiente.\n Detalhes em log.txt.");
    }
    Log_e("boot", "after TCBManajer_Init");
    AndroidGLView_setGlobalWork(g_view, g_gw);
    g_activity->gw = g_gw;
    g_activity->context = ctx;
    g_activity->mGLSurfaceView = g_view;

    InputDispatcher input;
    Input_init(&input, 480, 272);
    /* Um unico cursor por vez, decidido pelo estado do jogo (sem alternancia pelo jogador):
     *  - antes de o jogo criar o seu cursor (titulo, que avanca com toque em qualquer ponto): X = toque;
     *  - depois de Utility.createGPoint() (menus): so a bolinha do jogo (WhiteBallController), sempre
     *    visivel; direcional/analogico movem e X clica nela. Com as duas ativas, cada toque falso
     *    escondia a bolinha (Utility.onRealPointerUsed) e clicava num cursor invisivel. */
    input.touchEmulation = true;
    input.onKey = on_key;
    input.onTouch = on_touch;
    input.onGenericMotion = on_motion;

    AndroidGLRender_onSurfaceCreated(g_view->glRenderer, HOST_GL10, NULL);
    AndroidGLRender_onSurfaceChanged(g_view->glRenderer, HOST_GL10, 480, 272);

    /* Depuracao no PPSSPP: se existir emushot.txt (um numero de quadro), pede ao emulador
     * uma captura nesse quadro (devctl "kemulator:" 0x20). Numa PSP real o devctl falha e nada acontece. */
    g_pumpIn = &input; ap_sleep_hook = ui_pump;
    int shotFrame = -1;
    { char sp[300]; snprintf(sp, sizeof sp, "%s/emushot.txt", root); FILE *sf = fopen(sp, "r"); if (sf) { if (fscanf(sf, "%d", &shotFrame) != 1) shotFrame = -1; fclose(sf); } }
    int traceFrames = 0;
    for (;;) {
        bool trace = traceFrames < 3;
        if (trace) Log_ef("frame", "f%d before Input_poll", traceFrames);
        input.touchEmulation = (Utility_whiteBall == NULL) && !UiOverlay_active();
        PROF_BEGIN(PROF_INPUT); Input_poll(&input); PROF_END(PROF_INPUT);
        if (trace) Log_ef("frame", "f%d after Input_poll", traceFrames);
        PROF_BEGIN(PROF_LOOPER); Looper_loopOnce(); PROF_END(PROF_LOOPER);
        if (trace) Log_ef("frame", "f%d after Looper_loopOnce", traceFrames);
        GLES_beginFrame();
        if (trace) Log_ef("frame", "f%d after GLES_beginFrame", traceFrames);
        PROF_BEGIN(PROF_ONDRAW); AndroidGLRender_onDrawFrame(g_view->glRenderer, HOST_GL10); PROF_END(PROF_ONDRAW);
        if (trace) Log_ef("frame", "f%d after onDrawFrame", traceFrames);
        TCB_video_frame();               /* video do Video.dac por cima do jogo (src/tcb_video.c) */
        UiOverlay_draw(input.cx, input.cy, 1.f, 480, 272, false);   /* dialogos/toasts do Android */
        PROF_BEGIN(PROF_GLEND); GLES_endFrame(); PROF_END(PROF_GLEND);
        ap_prof_scan_tasks(); ap_prof_frame();
        J2C_str_frame_end();             /* libera as Strings temporarias do quadro */
        ap_plat_log_tick();
        if (trace) Log_ef("frame", "f%d after GLES_endFrame", traceFrames);
        if (traceFrames == shotFrame) {
            Log_ef("frame", "f%d: captura pedida ao emulador", traceFrames);
            sceIoDevctl("kemulator:", 0x20, NULL, 0, NULL, 0);
        }
        traceFrames++;
    }
    return 0;
}
#endif
