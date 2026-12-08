/* j2c v4: AndroidGLView */
#include "j2c_all.h"

int32_t AndroidGLView_REQUEST_BLUETOOTH_SETUP;
int32_t AndroidGLView_REQUEST_SMAP_SETUP;
void AndroidGLView___init(AndroidGLView *self, Context * context) {
    if (!self) return;
    0;
    (self->self = NULL);
    (self->_context = NULL);
    (self->glRenderer = NULL);
    (self->gw = NULL);
    if (AndroidGLRender_isDeviceSupportGLES2()) {
        {
        J2C_TODO("metodo desconhecido", "setEGLContextClientVersion");
        J2C_TODO("metodo desconhecido", "setPreserveEGLContextOnPause");
        }
    }
    (self->glRenderer = AndroidGLRender_new());
    (self->_context = context);
    (self->self = self);
    J2C_TODO("metodo desconhecido", "setZOrderOnTop");
    J2C_TODO("metodo desconhecido", "setZOrderMediaOverlay");
}

AndroidGLView *AndroidGLView_new(Context * context) {
    AndroidGLView *self = (AndroidGLView *)J2C_OBJECT_CALLOC(1, sizeof(AndroidGLView));
    if (!self) return NULL;
    self->__cls = AndroidGLView_CLSID;
    AndroidGLView___init(self, context);
    return self;
}

/* completo: 0 TODO */
void AndroidGLView_BluetoothEnd(AndroidGLView *self) {
    j2c_virt_dispose_0((void *)(ConnectionManajer_getInstance()));
    ConnectionManajer_clearInstance();
}

/* Multiplayer: no Android abre a Activity WifiSearch (startActivityForResult). Aqui a "Activity" roda no proprio processo: WifiSearch_onCreate monta a
 * tela (content view da sobreposicao de UI) e os dialogos; ao terminar, WifiSearch_killBluetooth entrega o resultado como touhouflowerstap.onActivityResult. */
AndroidGLView *g_net_view;
WifiSearch *g_net_wifi;   /* tela de busca aberta (teste automatico de LAN no PC: test_battle.c TCB_LAN) */
/* Multiplayer: no Android abre a Activity WifiSearch (startActivityForResult). Aqui a "Activity" roda no proprio processo: WifiSearch_onCreate monta a
 * tela (content view da sobreposicao de UI) e os dialogos; ao terminar, WifiSearch_killBluetooth entrega o resultado como touhouflowerstap.onActivityResult. */
AndroidGLView *g_net_view;
WifiSearch *g_net_wifi;   /* tela de busca aberta (teste automatico de LAN no PC: test_battle.c TCB_LAN) */
/* Multiplayer: no Android abre a Activity WifiSearch (startActivityForResult). Aqui a "Activity" roda no proprio processo: WifiSearch_onCreate monta a
 * tela (content view da sobreposicao de UI) e os dialogos; ao terminar, WifiSearch_killBluetooth entrega o resultado como touhouflowerstap.onActivityResult. */
AndroidGLView *g_net_view;
WifiSearch *g_net_wifi;   /* tela de busca aberta (teste automatico de LAN no PC: test_battle.c TCB_LAN) */
/* Multiplayer: no Android abre a Activity WifiSearch (startActivityForResult). Aqui a "Activity" roda no proprio processo: WifiSearch_onCreate monta a
 * tela (content view da sobreposicao de UI) e os dialogos; ao terminar, WifiSearch_killBluetooth entrega o resultado como touhouflowerstap.onActivityResult. */
AndroidGLView *g_net_view;
WifiSearch *g_net_wifi;   /* tela de busca aberta (teste automatico de LAN no PC: test_battle.c TCB_LAN) */
/* Multiplayer: no Android abre a Activity WifiSearch (startActivityForResult). Aqui a "Activity" roda no proprio processo: WifiSearch_onCreate monta a
 * tela (content view da sobreposicao de UI) e os dialogos; ao terminar, WifiSearch_killBluetooth entrega o resultado como touhouflowerstap.onActivityResult. */
AndroidGLView *g_net_view;
WifiSearch *g_net_wifi;   /* tela de busca aberta (teste automatico de LAN no PC: test_battle.c TCB_LAN) */
/* Multiplayer: no Android abre a Activity WifiSearch (startActivityForResult). Aqui a "Activity" roda no proprio processo: WifiSearch_onCreate monta a
 * tela (content view da sobreposicao de UI) e os dialogos; ao terminar, WifiSearch_killBluetooth entrega o resultado como touhouflowerstap.onActivityResult. */
AndroidGLView *g_net_view;
WifiSearch *g_net_wifi;   /* tela de busca aberta (teste automatico de LAN no PC: test_battle.c TCB_LAN) */
void AndroidGLView_BluetoothStart(AndroidGLView *self) {
    (self->gw->iBluetoothOK = 0);
    (self->gw->bRenderStop = true);
    g_net_view = self;
    WifiSearch * w = WifiSearch_new();
    g_net_wifi = w;
    WifiSearch_onCreate(w, NULL);
}

/* completo: 0 TODO */
void AndroidGLView_Dispose(AndroidGLView *self) {
}

/* completo: 0 TODO */
void AndroidGLView_LowMemory(AndroidGLView *self) {
}

/* completo: 0 TODO */
void AndroidGLView_SmapEnd(AndroidGLView *self) {
    (self->gw->iSmapEnd = AndroidGLView_REQUEST_BLUETOOTH_SETUP);
    (self->gw->bRenderStop = false);
}

/* Sala de musica: no Android e a Activity smap. Sem esta tela o jogo parava de desenhar (bRenderStop) e nunca voltava. */
void PortMenu_musicRoom(void);
/* Sala de musica: no Android e a Activity smap. Sem esta tela o jogo parava de desenhar (bRenderStop) e nunca voltava. */
void PortMenu_musicRoom(void);
/* Sala de musica: no Android e a Activity smap. Sem esta tela o jogo parava de desenhar (bRenderStop) e nunca voltava. */
void PortMenu_musicRoom(void);
/* Sala de musica: no Android e a Activity smap. Sem esta tela o jogo parava de desenhar (bRenderStop) e nunca voltava. */
void PortMenu_musicRoom(void);
/* Sala de musica: no Android e a Activity smap. Sem esta tela o jogo parava de desenhar (bRenderStop) e nunca voltava. */
void PortMenu_musicRoom(void);
/* Sala de musica: no Android e a Activity smap. Sem esta tela o jogo parava de desenhar (bRenderStop) e nunca voltava. */
void PortMenu_musicRoom(void);
void AndroidGLView_SmapStart(AndroidGLView *self) {
    (self->gw->iSmapEnd = 0);
    (self->gw->bRenderStop = true);
    PortMenu_musicRoom();
}

/* Loja (Activity CharStore): no Android e uma tela propria; aqui e PortMenu.store. */
void PortMenu_store(void);
/* Loja (Activity CharStore): no Android e uma tela propria; aqui e PortMenu.store. */
void PortMenu_store(void);
/* Loja (Activity CharStore): no Android e uma tela propria; aqui e PortMenu.store. */
void PortMenu_store(void);
/* Loja (Activity CharStore): no Android e uma tela propria; aqui e PortMenu.store. */
void PortMenu_store(void);
/* Loja (Activity CharStore): no Android e uma tela propria; aqui e PortMenu.store. */
void PortMenu_store(void);
/* Loja (Activity CharStore): no Android e uma tela propria; aqui e PortMenu.store. */
void PortMenu_store(void);
void AndroidGLView_StoreStart(AndroidGLView *self) {
    (self->gw->iSmapEnd = 0);
    (self->gw->bRenderStop = true);
    PortMenu_store();
}

/* completo: 0 TODO */
void AndroidGLView_onActivityResult(AndroidGLView *self, int32_t i, int32_t i2, Intent * intent) {
    if ((i == AndroidGLView_REQUEST_BLUETOOTH_SETUP)) {
        {
        }
    }
}

/* completo: 0 TODO */
void AndroidGLView_onPause(AndroidGLView *self) {
    VideoTexture_pauseAll();
    if ((self->gw != NULL)) {
        {
        (self->gw->bResume = false);
        (self->gw->iPauseWait = 3);
        (self->gw->bAppPause = true);
        }
    }
    SoundEffect_pauseBgm(SoundEffect_getInstance());
}

/* parcial: 1 TODO */
void AndroidGLView_onResume(AndroidGLView *self) {
    VideoTexture_resumeAll();
    if ((self->gw != NULL)) {
        {
        (self->gw->bResume = true);
        }
    }
    J2C_TODO("super sem base traduzida");
    SoundEffect_stopBgm(SoundEffect_getInstance());
}

/* completo: 0 TODO */
void AndroidGLView_onStop(AndroidGLView *self) {
    VideoTexture_pauseAll();
    if ((self->gw != NULL)) {
        {
        (self->gw->bResume = false);
        (self->gw->iPauseWait = 3);
        (self->gw->bAppPause = true);
        }
    }
    SoundEffect_stopBgm(SoundEffect_getInstance());
}

/* completo: 0 TODO */
bool AndroidGLView_onTouchEvent(AndroidGLView *self, MotionEvent * motionEvent) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t action = MotionEvent_getAction(motionEvent);
            int32_t pointerCount = MotionEvent_getPointerCount(motionEvent);
            int32_t actionIndex = MotionEvent_getActionIndex(motionEvent);
            switch ((action & 255)) {
            case 0:
                Utility_onRealPointerUsed();
                KeyData_Set(self->gw->keyData, (((int32_t)((MotionEvent_getX(motionEvent, actionIndex) * self->gw->fScreenScale))) - self->gw->iScreenOffsetX), (((int32_t)((MotionEvent_getY(motionEvent, actionIndex) * self->gw->fScreenScale))) - self->gw->iScreenOffsetY), AndroidGLView_REQUEST_BLUETOOTH_SETUP, MotionEvent_getPointerId(motionEvent, 0));
                break;
            case 1:
                KeyData_Clear(self->gw->keyData, MotionEvent_getPointerId(motionEvent, 0));
                break;
            case 2:
                for (int32_t i = 0; (i < pointerCount); (i += AndroidGLView_REQUEST_BLUETOOTH_SETUP)) {
                    {
                    KeyData_Set(self->gw->keyData, (((int32_t)((MotionEvent_getX(motionEvent, i) * self->gw->fScreenScale))) - self->gw->iScreenOffsetX), (((int32_t)((MotionEvent_getY(motionEvent, i) * self->gw->fScreenScale))) - self->gw->iScreenOffsetY), 0, MotionEvent_getPointerId(motionEvent, i));
                    }
                }
                break;
            case 5:
                if ((actionIndex >= 0)) {
                    {
                    KeyData_Set(self->gw->keyData, (((int32_t)((MotionEvent_getX(motionEvent, actionIndex) * self->gw->fScreenScale))) - self->gw->iScreenOffsetX), (((int32_t)((MotionEvent_getY(motionEvent, actionIndex) * self->gw->fScreenScale))) - self->gw->iScreenOffsetY), AndroidGLView_REQUEST_BLUETOOTH_SETUP, MotionEvent_getPointerId(motionEvent, actionIndex));
                    break;
                    }
                }
                break;
            case 6:
                if ((actionIndex >= 0)) {
                    {
                    KeyData_Clear(self->gw->keyData, MotionEvent_getPointerId(motionEvent, actionIndex));
                    break;
                    }
                }
                break;
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
    return true;
}

/* parcial: 4 TODO */
void AndroidGLView_setGlobalWork(AndroidGLView *self, GlobalWork * globalWork) {
    (self->gw = globalWork);
    (self->gw->context = self->_context);
    (self->gw->sFilesPath = J2C_TODO("String.getPath"));
    (self->gw->glview = self);
    if ((self->glRenderer != NULL)) {
        {
        AndroidGLRender_setGlobalWork(self->glRenderer, globalWork);
        J2C_TODO("metodo desconhecido", "setRenderer");
        if ((30 >= 34)) {
            {
            J2C_TODO("metodo desconhecido", "setRenderMode");
            Handler * handler = Handler_new(NULL);
            Handler_postDelayed(handler, (Runnable)AndroidGLView_anon1_run, AndroidGLView_anon1_new(self, handler), (int64_t)(16));
            }
        }
        }
    }
}

/* parcial: 3 TODO */
void AndroidGLView_startBrowser(AndroidGLView *self, const char * str) {
    (self->gw->bRenderStop = true);
    J2C_TODO("metodo de objeto externo", "Activity.startActivityForResult");
}

void AndroidGLView__clinit(void) {
    AndroidGLView_REQUEST_BLUETOOTH_SETUP = 1;
    AndroidGLView_REQUEST_SMAP_SETUP = 2;
}

