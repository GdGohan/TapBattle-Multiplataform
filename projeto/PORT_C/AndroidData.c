/* j2c v4: AndroidData */
#include "j2c_all.h"

const char * AndroidData_ORIGEM;
const char * AndroidData_PREFS_NAME;
const char * AndroidData_KEY_URI;
bool AndroidData_Android14;
bool AndroidData_privatem;
bool AndroidData_privatem2;
const char * AndroidData_Android;
const char * AndroidData_privatee;
const char * AndroidData_privatee2;
const char * AndroidData_assetsString;
bool AndroidData_sucesso;
bool AndroidData_assets;
void AndroidData___init(AndroidData *self) {
    if (!self) return;
}

AndroidData *AndroidData_new(void) {
    AndroidData *self = (AndroidData *)J2C_OBJECT_CALLOC(1, sizeof(AndroidData));
    if (!self) return NULL;
    self->__cls = AndroidData_CLSID;
    AndroidData___init(self);
    return self;
}

/* completo: 0 TODO */
File * AndroidData_getBaseFile(Context * ctx, const char * filename) {
    if (AndroidData_Android14) {
        {
        return File_new2(Context_getExternalFilesDirWithType(ctx, NULL), filename);
        }
    } else {
        {
        File * dir = File_new2(Environment_getExternalStorageDirectory(), "Documents/TFTB");
        return File_new2(dir, filename);
        }
    }
}

/* completo: 0 TODO */
File * AndroidData_getFile(Context * ctx, const char * filename) {
    return NetSync_overlayFile(filename, ModLoader_redirect(filename, AndroidData_getBaseFile(ctx, filename)));
}

/* parcial: 12 TODO */
void AndroidData_onCreate(AndroidData *self, Bundle * savedInstanceState) {
    J2C_TODO("super sem base traduzida");
    bool tv = AndroidData_isAndroidTV(self);
    (AndroidData_Android14 = (Str_eq(AndroidData_Android, "yes14") || tv));
    (AndroidData_privatem = Str_eq(AndroidData_privatee, "yepriv"));
    (AndroidData_privatem2 = Str_eq(AndroidData_privatee2, "customclpriv"));
    (AndroidData_assets = Str_eq(AndroidData_assetsString, "yesAs"));
    if ((!AndroidData_Android14)) {
        {
        if (((J2C_TODO("metodo desconhecido", "checkSelfPermission") == (-1)) || (J2C_TODO("metodo desconhecido", "checkSelfPermission") == (-1)))) {
            {
            J2C_TODO("metodo desconhecido", "requestPermissions");
            }
        }
        if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") >= J2C_TODO("campo de objeto sem tipo", "Q"))) {
            {
            if ((J2C_TODO("metodo desconhecido", "checkSelfPermission") == (-1))) {
                {
                J2C_TODO("metodo desconhecido", "requestPermissions");
                }
            }
            }
        }
        }
    }
    if (AndroidData_Android14) {
        {
        SharedPreferences * prefs = J2C_TODO("metodo desconhecido", "getSharedPreferences");
        const char * uriString = SharedPreferences_getString(prefs, AndroidData_KEY_URI, NULL);
        if ((uriString != NULL)) {
            {
            (self->uriPermitida = Uri_parse(uriString));
            }
        }
        File * dir = (tv ? J2C_TODO("metodo desconhecido", "getExternalFilesDir") : (File *)0);
        if (((dir != NULL) && File_exists(dir))) {
            {
            File * * files = File_listFiles(dir);
            if (((files != NULL) && (J2C_ALEN(files) > 0))) {
                {
                (AndroidData_sucesso = true);
                }
            }
            }
        }
        }
    } else {
        (AndroidData_sucesso = true);
    }
    if ((AndroidData_Android14 && (!AndroidData_sucesso))) {
        {
        AndroidData_verificarArquivos(self);
        }
    }
    if (AndroidData_sucesso) {
        {
        AndroidData_startActivity(self);
        }
    }
}

/* completo: 0 TODO */
bool AndroidData_isAndroidTV(Context * context) {
    UiModeManager * uiModeManager = ((UiModeManager *)(Context_getSystemService(context, Context_UI_MODE_SERVICE)));
    if ((uiModeManager != NULL)) {
        {
        return (UiModeManager_getCurrentModeType() == Configuration_UI_MODE_TYPE_TELEVISION);
        }
    }
    return false;
}

/* parcial: 2 TODO */
void AndroidData_verificarArquivos(AndroidData *self) {
    if ((30 >= J2C_TODO("campo de objeto sem tipo", "R"))) {
        {
        if ((self->uriPermitida == NULL)) {
            {
            AndroidData_solicitarPermissaoSAF(self);
            }
        } else {
            {
            AndroidData_moverArquivosSAF(self);
            }
        }
        }
    } else {
        {
        AndroidData_moverArquivosDireto(self);
        }
    }
}

/* parcial: 7 TODO */
void AndroidData_solicitarPermissaoSAF(AndroidData *self) {
    Intent * intent = J2C_TODO("new de classe externa", "Intent");
    J2C_TODO("metodo de objeto externo", "Intent.putExtra");
    J2C_TODO("metodo desconhecido", "startActivityForResult");
}

/* parcial: 13 TODO */
void AndroidData_onActivityResult(AndroidData *self, int32_t requestCode, int32_t resultCode, Intent * data) {
    J2C_TODO("super sem base traduzida");
    if ((((requestCode == 1) && (resultCode == J2C_TODO("campo desconhecido", "RESULT_OK"))) && (data != NULL))) {
        {
        (self->uriPermitida = j2c_virt_getData_0((void *)(data)));
        J2C_TODO("metodo de objeto sem tipo", "takePersistableUriPermission");
        SharedPreferences * prefs = J2C_TODO("metodo desconhecido", "getSharedPreferences");
        J2C_TODO("metodo de objeto sem tipo", "apply");
        AndroidData_moverArquivosSAF(self);
        }
    }
}

/* parcial: 2 TODO */
void AndroidData_moverArquivosDireto(AndroidData *self) {
    File * origem = File_new2(Environment_getExternalStorageDirectory(), AndroidData_ORIGEM);
    File * destino = ((!AndroidData_Android14) ? J2C_TODO("metodo desconhecido", "getCacheDir") : J2C_TODO("metodo desconhecido", "getExternalFilesDir"));
    if ((!File_exists(origem))) {
        {
        return;
        }
    }
    AndroidData_moverDiretorio(self, origem, destino);
    AndroidData_launchGame(self);
}

/* completo: 0 TODO */
void AndroidData_launchGame(AndroidData *self) {
    ModLoader_show(self, AndroidData_anon1_new(self));
}

/* parcial: 2 TODO */
void AndroidData_openGame(AndroidData *self) {
    Intent * i = J2C_TODO("new de classe externa", "Intent");
    AndroidData_startActivity(self);
}

/* completo: 0 TODO */
void AndroidData_moverDiretorio(AndroidData *self, File * origem, File * destino) {
    if (((!File_exists(destino)) && (!File_mkdirs(destino)))) {
        {
        Log_e("MoverDiretorio", J2C_concat("Falha ao criar diretório: ", File_getAbsolutePath(destino)));
        return;
        }
    }
    File * * arquivos = File_listFiles(origem);
    if ((arquivos != NULL)) {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(arquivos); j2c_iNone++) {
            File * arquivo = arquivos[j2c_iNone];
            {
            File * novoDestino = File_new2(destino, File_getName(arquivo));
            if (File_isDirectory(arquivo)) {
                {
                AndroidData_moverDiretorio(self, arquivo, novoDestino);
                }
            } else {
                {
                AndroidData_moverArquivo(self, arquivo, novoDestino);
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void AndroidData_moverArquivo(AndroidData *self, File * origem, File * destino) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            InputStream * in = FileInputStream_new(origem);
            OutputStream * out = FileOutputStream_new(destino);
            int8_t * buffer = J2C_NEWARR(int8_t, 1024);
            int32_t volatile len;
            while (((len = InputStream_readArray(in, buffer)) > 0)) {
                {
                OutputStream_write(out, buffer, 0, len);
                }
            }
            InputStream_close(in);
            OutputStream_close(out);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Log_ef("MoverArquivo", "Erro ao mover arquivo", e);
            }
        }
    }
}

/* parcial: 4 TODO */
bool AndroidData_isDirectoryNotEmpty(AndroidData *self, Uri * uri, ContentResolver * contentResolver) {
    char scheme[16];
    if ((uri != NULL) && Uri_getScheme(uri, scheme, sizeof(scheme)) && Str_eq(scheme, "content")) {
        {
        /* J2C_REVIEW: try/catch aproximado */
        {
            Cursor * cursor = J2C_TODO("API externa sem esse metodo", "ContentResolver.query");
            if (((cursor != NULL) && J2C_TODO("metodo de objeto externo", "Cursor.moveToFirst"))) {
                {
                bool j2c_return_1 = (J2C_TODO("metodo de objeto externo", "Cursor.getCount") > 0);
                J2C_TODO("close de recurso sem stub", "Cursor");
                return j2c_return_1;
                }
            }
            J2C_TODO("close de recurso sem stub", "Cursor");
        }
        }
    }
    return false;
}

/* completo: 0 TODO */
void AndroidData_moverArquivosSAF(AndroidData *self) {
    if ((self->uriPermitida == NULL)) {
        {
        AndroidData_solicitarPermissaoSAF(self);
        return;
        }
    }
    Thread * thread = Thread_new((Task)j2c_tramp_Task_run_0, (void *)(AndroidData_anon2_new(self)));
    Thread_start(thread);
}

/* parcial: 8 TODO */
void AndroidData_moverPastaSAF(AndroidData *self, Uri * origemUri, File * destino) {
    DocumentFile * origem = J2C_TODO("metodo de objeto sem tipo", "fromTreeUri");
    if ((((origem != NULL) && J2C_TODO("metodo de objeto externo", "DocumentFile.isDirectory")) && (destino != NULL))) {
        {
        if ((!File_exists(destino))) {
            {
            File_mkdirs(destino);
            }
        }
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(J2C_TODO("metodo de objeto externo", "DocumentFile.listFiles")); j2c_iNone++) {
            DocumentFile * file = (DocumentFile *)J2CList_get(J2C_TODO("metodo de objeto externo", "DocumentFile.listFiles"), j2c_iNone);
            {
            File * novoDestino = File_new2(destino, J2C_TODO("metodo de objeto externo", "DocumentFile.getName"));
            if (J2C_TODO("metodo de objeto externo", "DocumentFile.isDirectory")) {
                {
                AndroidData_moverPastaSAF(self, J2C_TODO("metodo de objeto externo", "DocumentFile.getUri"), novoDestino);
                }
            } else {
                {
                AndroidData_moverArquivoSAF(self, J2C_TODO("metodo de objeto externo", "DocumentFile.getUri"), novoDestino);
                }
            }
            }
        }
        }
    }
}

/* parcial: 2 TODO */
void AndroidData_moverArquivoSAF(AndroidData *self, Uri * origemUri, File * destino) {
    /* J2C_REVIEW: try/catch aproximado */
    {
        InputStream * is = J2C_TODO("metodo de objeto sem tipo", "openInputStream");
        FileOutputStream * os = FileOutputStream_new(destino);
        if (((is != NULL) && (os != NULL))) {
            {
            int8_t * buffer = J2C_NEWARR(int8_t, 1024);
            int32_t len;
            while (((len = InputStream_readArray(is, buffer)) > 0)) {
                {
                OutputStream_write(&os->out, (const uint8_t *)buffer, 0, len);
                }
            }
            }
        }
        FileOutputStream_close(os);
        InputStream_close(is);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* completo: 0 TODO */
void AndroidData_startActivity(AndroidData *self) {
    if (AndroidData_sucesso) {
        {
        AndroidData_launchGame(self);
        }
    } else {
        {
        AndroidData_startActivity(self);
        }
    }
}

void AndroidData__clinit(void) {
    AndroidData_ORIGEM = "Documents/TFTB";
    AndroidData_PREFS_NAME = "AppPrefs";
    AndroidData_KEY_URI = "uriPermitida";
    AndroidData_Android14 = false;
    AndroidData_privatem = false;
    AndroidData_privatem2 = false;
    AndroidData_Android = "not14";
    AndroidData_privatee = "nopriv";
    AndroidData_privatee2 = "originalpriv";
    AndroidData_assetsString = "notAs";
    AndroidData_sucesso = false;
    AndroidData_assets = false;
}

