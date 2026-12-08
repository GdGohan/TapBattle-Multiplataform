/* j2c v4: AndroidGLRender */
#include "j2c_all.h"
#include "ap_prof.h"

bool AndroidGLRender_bDebugPause;
bool AndroidGLRender_bStory;
void AndroidGLRender___init(AndroidGLRender *self) {
    if (!self) return;
}

AndroidGLRender *AndroidGLRender_new(void) {
    AndroidGLRender *self = (AndroidGLRender *)J2C_OBJECT_CALLOC(1, sizeof(AndroidGLRender));
    if (!self) return NULL;
    self->__cls = AndroidGLRender_CLSID;
    self->gw = NULL;
    self->tm = TCBManajer_new();
    self->bInit = false;
    self->bContextCreated = false;
    self->gl20 = NULL;
    AndroidGLRender___init(self);
    return self;
}

/* completo: 0 TODO */
GL10 * AndroidGLRender_activeGL(AndroidGLRender *self, GL10 * raw) {
    return ((self->gl20 != NULL) ? self->gl20 : raw);
}

/* parcial: 2 TODO */
bool AndroidGLRender_isDeviceSupportGLES2(void) {
#ifdef TCB_GLES1
    return false;
#else
    static int es2 = -1;
    if (es2 < 0) { const char *e = getenv("TCB_GLES1"); es2 = !(e && *e && *e != '0'); }
    return es2 != 0;
#endif
}

void AndroidGLRender_InitScreen(AndroidGLRender *self, GL10 * gl10, int32_t width, int32_t height) {
    (self->gw->iScreenBaseWidth = width);
    (self->gw->iScreenBaseHeight = height);
    (self->gw->fScreenScale = (320.0f / height));
    (self->gw->iScreenScalWidth = ((int32_t)((width * self->gw->fScreenScale))));
    (self->gw->iScreenScalHeight = 320);
    (self->gw->iScreenScalWidthMax = 568);
    (self->gw->iFrameScalWidth = 0);
    (self->gw->iFrameScalHeight = 0);
    (self->gw->build_model = "PSP");
    (self->gw->build_version[0] = 6);
    (self->gw->build_version[1] = 0);
    (self->gw->fScreenGameScale = (self->gw->iScreenScalWidth / 480.0f));
    (self->gw->iScreenOffsetX = ((self->gw->iScreenScalWidth - 480) / 2));
    (self->gw->iScreenDrawOffsetX = (-((self->gw->iScreenScalWidth / 2) - self->gw->iScreenOffsetX)));
    (self->gw->iScreenDrawOffsetY = (-(self->gw->iScreenScalHeight / 2)));
    if (((self->gl20 == NULL) && AndroidGLRender_isDeviceSupportGLES2())) {
        (self->gl20 = GL20_new());
    }
    (gl10 = AndroidGLRender_activeGL(self, gl10));
    glViewport(0, 0, width, height);
    glEnable(3042);          /* GL_BLEND */
    glBlendFunc(770, 771);   /* SRC_ALPHA, ONE_MINUS_SRC_ALPHA */
    glDisable(3024);         /* GL_DITHER */
    if ((self->gl20 != NULL)) {
        {
        Graphics2D_setFixedFunction(Graphics2D_getInstance(), false);
        Graphics2D_InitGL(Graphics2D_getInstance(), self->gw);
        }
    } else {
        {
        Graphics2D_InitFixed(Graphics2D_getInstance(), self->gw, gl10);
        }
    }
    {
    GL10_glMatrixMode(5889);
    GL10_glLoadIdentity();
    GL10_glOrthof((-(self->gw->iScreenScalWidth / 2.0f)), (self->gw->iScreenScalWidth / 2.0f), (-(self->gw->iScreenScalHeight / 2.0f)), (self->gw->iScreenScalHeight / 2.0f), (-100.0f), 100.0f);
    GL10_glMatrixMode(5888);
    GL10_glLoadIdentity();
    }
    if (self->bContextCreated) {
        {
        (self->bContextCreated = false);
        if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBManajer_CLSID))) {
            {
            ((TCBManajer *)(self->tm));
            }
        } else if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBMan_2_CLSID))) {
            {
            ((TCBMan_2 *)(self->tm));
            }
        }
        }
    }
    (self->bInit = true);
}

void AndroidGLRender_onDrawFrame(AndroidGLRender *self, GL10 * gl10) {
    (gl10 = AndroidGLRender_activeGL(self, gl10));
    while (((AndroidGLRender_bDebugPause || AndroidGLRender_bStory) || XMLBattleAnimationEngine_pausegm)) {
        {
        if (NewsData_draw) {
            return;
        }
        /* J2C_REVIEW: try/catch aproximado */
        Thread_sleep(100);
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
    }
    if ((((!self->bInit) || (self->gw == NULL)) || (self->tm == NULL))) {
        {
        return;
        }
    }
    if ((self->gw != NULL)) {
        {
        PROF_BEGIN(PROF_ANIM);
        if ((Utility_GIFtex != NULL)) {
            {
            J2CIter * it = J2CList_iter(Utility_GIFtex);
            while (J2CIter_hasNext(it)) {
                {
                AndroidGLTexture * tex = J2CIter_next(it);
                if (AndroidGLTexture_isGIF(tex)) {
                    {
                    AndroidGLTexture_updateGIFFrame(tex, gl10);
                    }
                } else if (AndroidGLTexture_isAPNG(tex)) {
                    {
                    AndroidGLTexture_updateAPNGFrame(tex, gl10);
                    }
                } else if (AndroidGLTexture_isVideo(tex)) {
                    {
                    AndroidGLTexture_updateVideoFrame(tex, gl10);
                    }
                } else {
                    {
                    J2CIter_remove(it);
                    }
                }
                }
            }
            J2CIter_free(it);
            }
        }
        PROF_END(PROF_ANIM);
        PROF_BEGIN(PROF_MODEL);
        if ((GameData_temp != NULL)) {
            {
            J2CIter * m = J2CList_iter(GameData_temp->models);
            while (J2CIter_hasNext(m)) {
                {
                AndroidGLModelWithTransform * model = J2CIter_next(m);
                AndroidGLModelWithTransform_draw(model, gl10);
                }
            }
            J2CIter_free(m);
            }
        }
        if ((GameData_temp2 != NULL)) {
            {
            J2CIter * n = J2CList_iter(GameData_temp2->models2);
            while (J2CIter_hasNext(n)) {
                {
                AndroidGLModelWithTransform * model2 = J2CIter_next(n);
                AndroidGLModelWithTransform_draw(model2, gl10);
                }
            }
            J2CIter_free(n);
            }
        }
        }
    }
    PROF_END(PROF_MODEL);
    if (((self->gl20 != NULL) && ((GameData_temp != NULL) || (GameData_temp2 != NULL)))) {
        {
        Graphics2D_invalidateGLState(Graphics2D_getInstance());
        }
    }
    if (TCBManajer_bChrLoading) {
        return;
    }
    /* J2C_REVIEW: try/catch aproximado */
    if ((!KeyguardManager_inKeyguardRestrictedInputMode())) {
        {
        GlobalWork_setTCBM(self->gw, self->tm);
        (self->gw->gl = gl10);
        if ((!self->gw->bThreadActive)) {
            {
            if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBManajer_CLSID))) {
                {
                ((TCBManajer *)(self->tm));
                }
            } else if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBMan_2_CLSID))) {
                {
                ((TCBMan_2 *)(self->tm));
                }
            }
            (self->gw->gl = NULL);
            ((Activity *)(self->gw->context));
            return;
            }
        }
        if ((self->gw->bAppPause || (self->gw->iPauseWait > 0))) {
            {
            if ((self->gw->iPauseWait == 3)) {
                {
                (self->gw->bAppPause = false);
                (self->gw->gl = NULL);
                }
            }
            (self->gw->iPauseWait--);
            return;
            }
        }
        if ((!self->gw->bRenderStop)) {
            PROF_BEGIN(PROF_RUN);
            TCBManajer_Run((TCBManajer *)self->tm, self->gw);
            PROF_END(PROF_RUN);
        }
        (self->gw->gl = NULL);
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* completo: 0 TODO */
void AndroidGLRender_onSurfaceChanged(AndroidGLRender *self, GL10 * gl10, int32_t width, int32_t height) {
    AndroidGLRender_InitScreen(self, gl10, width, height);
}

/* completo: 0 TODO */
void AndroidGLRender_onSurfaceCreated(AndroidGLRender *self, GL10 * gl10, EGLConfig * config) {
    (self->bContextCreated = true);
    (self->gl20 = (AndroidGLRender_isDeviceSupportGLES2() ? GL20_new() : NULL));
    if ((self->gw->iScreenBaseWidth > 0)) {
        {
        AndroidGLRender_InitScreen(self, gl10, self->gw->iScreenBaseWidth, self->gw->iScreenBaseHeight);
        }
    }
}

/* completo: 0 TODO */
void AndroidGLRender_resumeBGM(AndroidGLRender *self) {
    if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBManajer_CLSID))) {
        {
        j2c_virt_resumeBGM_1((void *)(((TCBManajer *)(self->tm))), self->gw);
        }
    } else if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBMan_2_CLSID))) {
        {
        TCBMan_2_resumeBGM(((TCBMan_2 *)(self->tm)), self->gw);
        }
    }
}

/* completo: 0 TODO */
void AndroidGLRender_suspendBGM(AndroidGLRender *self) {
    if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBManajer_CLSID))) {
        {
        j2c_virt_suspendBGM_0((void *)(((TCBManajer *)(self->tm))));
        }
    } else if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBMan_2_CLSID))) {
        {
        TCBMan_2_suspendBGM(((TCBMan_2 *)(self->tm)));
        }
    }
}

/* No Android o setGlobalWork chama tm.Init(gw). No port, o game_boot.c (TCB_boot) ja chama TCBManajer_Init uma vez antes do
 * AndroidGLView_setGlobalWork e checa o retorno; chamar de novo aqui inicializaria o jogo duas vezes. Ate a correcao do cast com
 * seletor no j2c.py, a traducao gerava so "!ptr" (Init nunca era chamado aqui): este override mantem esse comportamento. */
/* No Android o setGlobalWork chama tm.Init(gw). No port, o game_boot.c (TCB_boot) ja chama TCBManajer_Init uma vez antes do
 * AndroidGLView_setGlobalWork e checa o retorno; chamar de novo aqui inicializaria o jogo duas vezes. Ate a correcao do cast com
 * seletor no j2c.py, a traducao gerava so "!ptr" (Init nunca era chamado aqui): este override mantem esse comportamento. */
void AndroidGLRender_setGlobalWork(AndroidGLRender *self, GlobalWork * globalWork) {
    (self->gw = globalWork);
    (self->_KeyguardManager = ((KeyguardManager *)(Context_getSystemService(globalWork->context, "keyguard"))));
}

void AndroidGLRender__clinit(void) {
    AndroidGLRender_bDebugPause = false;
    AndroidGLRender_bStory = false;
}

