/* j2c v4: touhouflowerstap */
#include "j2c_all.h"

void touhouflowerstap_pspCreate(touhouflowerstap *self);

/* PSP: a Activity Android nao existe, entao onCreate() nunca roda. Esta funcao faz a parte
 * de onCreate que o jogo precisa (tamanho de ConfigData e dos arrays por personagem) e os
 * carregamentos de arquivos de configuracao. Chamar depois de j2c_clinit_all() e de
 * Utility_activ/Utility_SetGlobalWork, antes de TCBManajer_Init. */
void touhouflowerstap_pspCreate(touhouflowerstap *self) {
    (void)self;
    (touhouflowerstap_totalchars = (touhouflowerstap_countCharFilesInAssets(Utility_activ) + touhouflowerstap_countCharFiles(Utility_activ)));
    (touhouflowerstap_configdata = ((int32_t)((((touhouflowerstap_totalchars >= 90) ? touhouflowerstap_totalchars : 90) * 143.4))));
    (TCBManajer_ConfigData = J2C_NEWARR(int8_t, touhouflowerstap_configdata));
    (TCBManajer_bCardLevelBuf = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCardNoSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCardVersionSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCharIndex = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCharNoSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCharVersionSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    Utility_writeExtraFiles();
    Utility_loadZeni();
    Utility_loadGamepadConfig();
    (NewsData_news = NULL);
}


int32_t touhouflowerstap_REQUEST_BLUETOOTH_SETUP;
int32_t touhouflowerstap_REQUEST_SMAP_SETUP;
int32_t touhouflowerstap_REQUEST_OVERLAY_PERMISSION;
bool touhouflowerstap_pause;
int32_t touhouflowerstap_totalchars;
int32_t touhouflowerstap_configdata;
int32_t touhouflowerstap_lng;
a * touhouflowerstap_privData;
int32_t touhouflowerstap_dataSize;
void touhouflowerstap___init(touhouflowerstap *self) {
    if (!self) return;
}

touhouflowerstap *touhouflowerstap_new(void) {
    touhouflowerstap *self = (touhouflowerstap *)J2C_OBJECT_CALLOC(1, sizeof(touhouflowerstap));
    if (!self) return NULL;
    self->__cls = touhouflowerstap_CLSID;
    self->gw = NULL;
    self->mGLSurfaceView = NULL;
    touhouflowerstap___init(self);
    return self;
}

/* completo: 0 TODO */
bool touhouflowerstap_onKeyUp(touhouflowerstap *self, int32_t keyCode, KeyEvent * event) {
    GamepadInput_onKeyUp(Utility_gamepad, keyCode, event);
    return true;
}

/* parcial: 1 TODO */
bool touhouflowerstap_onGenericMotionEvent(touhouflowerstap *self, MotionEvent * event) {
    if (GamepadInput_onGenericMotionEvent(Utility_gamepad, event)) {
        {
        return true;
        }
    }
    return J2C_TODO("super sem base traduzida");
}

/* parcial: 3 TODO */
void touhouflowerstap_getLocale(touhouflowerstap *self) {
    (self->gw->iLocale = 0);
    Locale * current = J2C_TODO("metodo de objeto sem tipo", "getDefault");
    const char * language = J2C_TODO("metodo de objeto externo", "Locale.getLanguage");
    if (Str_eq(language, "en")) {
        {
        (touhouflowerstap_lng = 1);
        }
    } else if (Str_eq(language, "pt")) {
        {
        (touhouflowerstap_lng = 2);
        }
    } else if (Str_eq(language, "es")) {
        {
        (touhouflowerstap_lng = 3);
        }
    } else {
        {
        (touhouflowerstap_lng = 0);
        }
    }
}

/* parcial: 1 TODO */
void touhouflowerstap_onActivityResult(touhouflowerstap *self, int32_t i, int32_t i2, Intent * intent) {
    J2C_TODO("super sem base traduzida");
    (self->gw->bRenderStop = false);
    if ((i == 2)) {
        {
        (self->gw->iSmapEnd = 1);
        }
    } else if ((i == 1)) {
        {
        if ((i2 == (-1))) {
            {
            (self->gw->iBluetoothOK = 1);
            j2c_virt_start_0((void *)(ConnectionManajer_getInstance()));
            }
        } else {
            {
            (self->gw->iBluetoothOK = (-1));
            j2c_virt_dispose_0((void *)(ConnectionManajer_getInstance()));
            ConnectionManajer_clearInstance();
            }
        }
        (self->gw->bluetoothIntent = NULL);
        (self->gw->bRenderStop = false);
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        J2C_UNUSED(0);
        Thread_sleep(20);
        }
    }
}

/* parcial: 16 TODO */
void touhouflowerstap_onDestroy(touhouflowerstap *self) {
    J2C_TODO("super sem base traduzida");
    J2C_TODO("metodo desconhecido", "stopService");
    LoadingOverlay_release();
    SoundEffect_dispose(SoundEffect_getInstance());
    if ((self->mGLSurfaceView != NULL)) {
        {
        AndroidGLView_Dispose(self->mGLSurfaceView);
        }
    }
    (self->mGLSurfaceView = NULL);
    if ((self->gw != NULL)) {
        {
        GlobalWork_dispose(self->gw);
        (self->gw = NULL);
        }
    }
    j2c_virt_dispose_0((void *)(ConnectionManajer_getInstance()));
    ConnectionManajer_clearInstance();
    Graphics2D_dispose(Graphics2D_getInstance());
    VideoTexture_releaseAll();
    J2C_TODO("metodo de objeto sem tipo", "clearFlags");
    J2C_TODO("metodo de objeto sem tipo", "clearFlags");
    (touhouflowerstap_pause = true);
    touhouflowerstap_clearAppCache(self, self);
    if (J2C_TODO("metodo desconhecido", "isFinishing")) {
        {
        VideoLog_flush();
        J2C_TODO("metodo de objeto sem tipo", "killProcess");
        }
    }
}

/* completo: 0 TODO */
void touhouflowerstap_clearAppCache(touhouflowerstap *self, Context * context) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    File * dir = Context_getCacheDir(context);
    if (((dir != NULL) && File_isDirectory(dir))) {
        {
        touhouflowerstap_deleteDir(self, dir);
        }
    }
}

/* completo: 0 TODO */
bool touhouflowerstap_deleteDir(touhouflowerstap *self, File * dir) {
    if (((dir != NULL) && File_isDirectory(dir))) {
        {
        const char * * children = File_list(dir);
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(children); j2c_iNone++) {
            const char * child = children[j2c_iNone];
            {
            bool success = touhouflowerstap_deleteDir(self, File_new2(dir, child));
            if ((!success)) {
                {
                return false;
                }
            }
            }
        }
        }
    }
    return File_delete(dir);
}

/* parcial: 1 TODO */
bool touhouflowerstap_onKeyDown(touhouflowerstap *self, int32_t i, KeyEvent * keyEvent) {
    GamepadInput_onKeyDown(Utility_gamepad, i, keyEvent);
    if (((i != 4) && (i != 82))) {
        {
        return J2C_TODO("super sem base traduzida");
        }
    }
    if ((self->gw == NULL)) {
        {
        return true;
        }
    }
    if ((Utility_DebugMode2() && (i == KeyEvent_KEYCODE_BACK))) {
        {
        DebugMenu_toggleDebugDialog();
        return true;
        }
    }
    (self->gw->bBackKey = true);
    return true;
}

/* parcial: 1 TODO */
void touhouflowerstap_onLowMemory(touhouflowerstap *self) {
    J2C_TODO("super sem base traduzida");
    if ((self->mGLSurfaceView != NULL)) {
        {
        AndroidGLView_LowMemory(self->mGLSurfaceView);
        }
    }
}

/* parcial: 6 TODO */
void touhouflowerstap_onPause(touhouflowerstap *self) {
    Intent * intent = J2C_TODO("new de classe externa", "Intent");
    if ((30 >= J2C_TODO("campo de objeto sem tipo", "O"))) {
        {
        J2C_TODO("metodo desconhecido", "startForegroundService");
        }
    } else {
        {
        J2C_TODO("metodo desconhecido", "startService");
        }
    }
    if ((self->mGLSurfaceView != NULL)) {
        {
        AndroidGLView_onPause(self->mGLSurfaceView);
        }
    }
    (touhouflowerstap_pause = true);
    J2C_TODO("super sem base traduzida");
}

/* parcial: 1 TODO */
void touhouflowerstap_onRestart(touhouflowerstap *self) {
    J2C_TODO("super sem base traduzida");
}

/* parcial: 3 TODO */
void touhouflowerstap_onResume(touhouflowerstap *self) {
    J2C_TODO("metodo desconhecido", "stopService");
    if ((self->gw != NULL)) {
        {
        GlobalWork_Init(self->gw);
        touhouflowerstap_getLocale(self);
        }
    }
    if ((self->mGLSurfaceView != NULL)) {
        {
        AndroidGLView_onResume(self->mGLSurfaceView);
        }
    }
    J2C_TODO("super sem base traduzida");
}

/* parcial: 3 TODO */
void touhouflowerstap_onStart(touhouflowerstap *self) {
    J2C_TODO("super sem base traduzida");
    J2C_TODO("metodo desconhecido", "stopService");
}

/* parcial: 1 TODO */
void touhouflowerstap_onStop(touhouflowerstap *self) {
    J2C_TODO("super sem base traduzida");
    if ((self->mGLSurfaceView != NULL)) {
        {
        AndroidGLView_onStop(self->mGLSurfaceView);
        }
    }
    (touhouflowerstap_pause = true);
}

/* parcial: 26 TODO */
void touhouflowerstap_onCreate(touhouflowerstap *self, Bundle * bundle) {
    J2C_TODO("super sem base traduzida");
    (Utility_activ = self);
    (touhouflowerstap_dataSize = (GlobalH_isPriv ? J2C_TODO("campo externo estatico", "GlobalH.DECO_DATA_SIZE") : (J2C_TODO("campo de objeto sem tipo", "a") ? Utility_getIntFromO() : 0)));
    if ((touhouflowerstap_dataSize != 0)) {
        (touhouflowerstap_privData = a_new(touhouflowerstap_dataSize, PrivGameData_temporalFile, 7000000, J2C_TODO("metodo desconhecido", "getAssets")));
    }
    (touhouflowerstap_totalchars = (touhouflowerstap_countCharFilesInAssets(Utility_activ) + touhouflowerstap_countCharFiles(Utility_activ)));
    (touhouflowerstap_configdata = ((int32_t)((((touhouflowerstap_totalchars >= 90) ? touhouflowerstap_totalchars : 90) * 143.4))));
    (TCBManajer_ConfigData = J2C_NEWARR(int8_t, touhouflowerstap_configdata));
    (TCBManajer_bCardLevelBuf = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCardNoSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCardVersionSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCharIndex = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCharNoSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCharVersionSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * * split = J2C_TODO("metodo de objeto sem tipo", "split");
            int32_t i3 = ((int32_t)(J2C_parseIntRadix((const char *)(split[0]), (int32_t)(10))));
            int32_t i4 = ((int32_t)(J2C_parseIntRadix((const char *)(split[1]), (int32_t)(10))));
            J2C_TODO("metodo desconhecido", "setRequestedOrientation");
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
    J2C_TODO("metodo desconhecido", "requestWindowFeature");
    J2C_TODO("metodo de objeto sem tipo", "addFlags");
    J2C_TODO("metodo de objeto sem tipo", "addFlags");
    if ((30 >= 19)) {
        {
        J2C_TODO("metodo de objeto sem tipo", "setFlags");
        J2C_TODO("metodo de objeto sem tipo", "setSystemUiVisibility");
        }
    }
    if ((30 >= 28)) {
        {
        if (Utility_useCutout()) {
            (J2C_TODO("campo de objeto sem tipo", "layoutInDisplayCutoutMode") = 1);
        } else {
            (J2C_TODO("campo de objeto sem tipo", "layoutInDisplayCutoutMode") = 0);
        }
        }
    }
    (self->gw = GlobalWork_new());
    Utility_SetGlobalWork(self->gw);
    touhouflowerstap_getLocale(self);
    Graphics2D_Init(Graphics2D_getInstance());
    (self->mGLSurfaceView = AndroidGLView_new(self));
    AndroidGLView_setGlobalWork(self->mGLSurfaceView, self->gw);
    Utility_writeExtraFiles();
    Utility_loadZeni();
    Utility_loadGamepadConfig();
    (NewsData_news = NULL);
    J2C_TODO("metodo desconhecido", "setContentView");
}

void touhouflowerstap_setTotalChars(void) {
    int32_t novoTotal = (touhouflowerstap_countCharFilesInAssets(Utility_activ) + touhouflowerstap_countCharFiles(Utility_activ));
    if ((touhouflowerstap_totalchars >= novoTotal)) {
        return;
    }
    (touhouflowerstap_totalchars = novoTotal);
    if ((touhouflowerstap_totalchars >= 90)) {
        {
        int32_t nc = ((int32_t)((touhouflowerstap_totalchars * 143.4)));
        (touhouflowerstap_configdata = nc);
        (TCBManajer_ConfigData = (int8_t *)J2C_arrcopyOf(TCBManajer_ConfigData, touhouflowerstap_configdata, sizeof(int8_t)));
        }
    }
    (TCBManajer_bCardLevelBuf = (int8_t *)J2C_arrcopyOf(TCBManajer_bCardLevelBuf, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCardNoSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCardNoSv, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCardVersionSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCardVersionSv, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCharIndex = (int8_t *)J2C_arrcopyOf(TCBManajer_bCharIndex, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCharNoSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCharNoSv, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCharVersionSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCharVersionSv, touhouflowerstap_totalchars, sizeof(int8_t)));
}

/* completo: 0 TODO */
void touhouflowerstap_ensureTotalChars(int32_t n) {
    while ((touhouflowerstap_totalchars < n)) {
        touhouflowerstap_addNewChar();
    }
}

void touhouflowerstap_addNewChar(void) {
    (touhouflowerstap_totalchars++);
    if ((touhouflowerstap_totalchars >= 90)) {
        {
        int32_t nc = ((int32_t)((touhouflowerstap_totalchars * 143.4)));
        (touhouflowerstap_configdata += (nc - touhouflowerstap_configdata));
        (TCBManajer_ConfigData = (int8_t *)J2C_arrcopyOf(TCBManajer_ConfigData, touhouflowerstap_configdata, sizeof(int8_t)));
        }
    }
    (TCBManajer_bCardLevelBuf = (int8_t *)J2C_arrcopyOf(TCBManajer_bCardLevelBuf, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCardNoSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCardNoSv, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCardVersionSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCardVersionSv, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCharIndex = (int8_t *)J2C_arrcopyOf(TCBManajer_bCharIndex, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCharNoSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCharNoSv, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCharVersionSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCharVersionSv, touhouflowerstap_totalchars, sizeof(int8_t)));
}

<<<<<<< HEAD
/* completo: 0 TODO */
int32_t touhouflowerstap_countCharFiles(Context * context) {
    int32_t count = 0;
    File * dir = AndroidData_getFile(context, "");
    if (((dir != NULL) && File_isDirectory(dir))) {
        {
        File * * files = File_listFiles(dir);
        if ((files != NULL)) {
            {
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
                File * file = files[j2c_iNone];
                {
                if (Str_contains(File_getName(file), "chardemo")) {
                    {
                    (count++);
                    }
                }
                }
            }
            }
        }
        }
=======
/* Personagem substituido (files) que tambem existe em assets ja foi contado em countCharFilesInAssets. */
int32_t touhouflowerstap_countCharFiles(Context * context) {
    int32_t count = 0;
    File * dir = AndroidData_getFile(context, "");
    File * * files = (((dir != NULL) && File_isDirectory(dir)) ? File_listFiles(dir) : NULL);
    if (files == NULL) return 0;
    for (int32_t i = 0; i < (int32_t)J2C_ALEN(files); i++) {
        const char * name = File_getName(files[i]);
        if (!Str_contains(name, "chardemo")) continue;
        FILE * f = AndroidData_assets ? AssetManager_open(Context_getAssets(context), name) : NULL;
        if (f != NULL) fclose(f);
        else count++;
>>>>>>> deec5fe (commit)
    }
    return count;
}

int32_t touhouflowerstap_countCharFilesInAssets(Context * context) {
    int32_t count = 0;
    /* J2C_REVIEW: try/catch aproximado */
    const char * * files = AssetManager_listJ(Context_getAssets(context), "");
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        const char * file = files[j2c_iNone];
        {
        if (((AndroidData_privatem || AndroidData_assets) && Str_contains(file, "chardemo"))) {   /* ext.o.a (reflexao) nao existe no port */
            {
            (count++);
            }
        }
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    return count;
}

/* completo: 0 TODO */
int32_t touhouflowerstap_countCardFiles(Context * context) {
    int32_t count = 0;
    File * dir = AndroidData_getFile(context, "");
    if (((dir != NULL) && File_isDirectory(dir))) {
        {
        File * * files = File_listFiles(dir);
        if ((files != NULL)) {
            {
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
                File * file = files[j2c_iNone];
                {
                if ((Str_contains(File_getName(file), "card") && (!Str_contains(File_getName(file), "card_")))) {
                    {
                    (count++);
                    }
                }
                }
            }
            }
        }
        }
    }
    return count;
}

/* parcial: 3 TODO */
int32_t touhouflowerstap_countCardFilesInAssets(Context * context) {
    int32_t count = 0;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    const char * * files = AssetManager_listJ(Context_getAssets(context), "");
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        const char * file = files[j2c_iNone];
        {
        if ((((GlobalH_isPriv && Str_contains(file, "card")) && (!Str_contains(file, "card_"))) || ((J2C_TODO("campo de objeto sem tipo", "a") && Str_contains(file, Utility_getStringArrayFromO()[16])) && (!Str_contains(file, Utility_getStringArrayFromO()[13]))))) {
            {
            (count++);
            }
        }
        }
    }
    return count;
}

void touhouflowerstap__clinit(void) {
    touhouflowerstap_REQUEST_BLUETOOTH_SETUP = 1;
    touhouflowerstap_REQUEST_SMAP_SETUP = 2;
    touhouflowerstap_REQUEST_OVERLAY_PERMISSION = 1001;
    touhouflowerstap_pause = false;
}

