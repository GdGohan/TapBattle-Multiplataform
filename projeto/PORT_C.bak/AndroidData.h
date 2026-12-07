/* j2c v4: AndroidData (de AndroidData.java) */
#ifndef J2C_ANDROIDDATA_H
#define J2C_ANDROIDDATA_H

typedef struct AndroidData {
    int32_t __cls;
    Uri * uriPermitida;
} AndroidData;

extern const char * AndroidData_ORIGEM;
extern const char * AndroidData_PREFS_NAME;
extern const char * AndroidData_KEY_URI;
extern bool AndroidData_Android14;
extern bool AndroidData_privatem;
extern bool AndroidData_privatem2;
extern const char * AndroidData_Android;
extern const char * AndroidData_privatee;
extern const char * AndroidData_privatee2;
extern const char * AndroidData_assetsString;
extern bool AndroidData_sucesso;
extern bool AndroidData_assets;

void AndroidData___init(AndroidData *self);
AndroidData *AndroidData_new(void);
File * AndroidData_getBaseFile(Context * ctx, const char * filename);
File * AndroidData_getFile(Context * ctx, const char * filename);
void AndroidData_onCreate(AndroidData *self, Bundle * savedInstanceState);
bool AndroidData_isAndroidTV(Context * context);
void AndroidData_verificarArquivos(AndroidData *self);
void AndroidData_solicitarPermissaoSAF(AndroidData *self);
void AndroidData_onActivityResult(AndroidData *self, int32_t requestCode, int32_t resultCode, Intent * data);
void AndroidData_moverArquivosDireto(AndroidData *self);
void AndroidData_launchGame(AndroidData *self);
void AndroidData_openGame(AndroidData *self);
void AndroidData_moverDiretorio(AndroidData *self, File * origem, File * destino);
void AndroidData_moverArquivo(AndroidData *self, File * origem, File * destino);
bool AndroidData_isDirectoryNotEmpty(AndroidData *self, Uri * uri, ContentResolver * contentResolver);
void AndroidData_moverArquivosSAF(AndroidData *self);
void AndroidData_moverPastaSAF(AndroidData *self, Uri * origemUri, File * destino);
void AndroidData_moverArquivoSAF(AndroidData *self, Uri * origemUri, File * destino);
void AndroidData_startActivity(AndroidData *self);
void AndroidData__clinit(void);
#endif
