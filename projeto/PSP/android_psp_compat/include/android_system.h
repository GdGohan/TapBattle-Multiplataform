#ifndef ANDROID_SYSTEM_H
#define ANDROID_SYSTEM_H
#include <stdlib.h>
/* Servicos de sistema do Android usados pelo java, e acesso a arquivos.
 * No PSP nao ha armazenamento com escopo (SAF/MediaStore/ContentResolver): tudo vira caminho direto em ms0:/. */

/* ---------------- Context.getSystemService(...) ---------------- */
#define Context_STORAGE_SERVICE "storage"
#define Context_AUDIO_SERVICE "audio"
#define Context_INPUT_SERVICE "input"
#define Context_UI_MODE_SERVICE "uimode"
#define Context_WINDOW_SERVICE "window"
#define Context_ACTIVITY_SERVICE "activity"
/* Servicos conhecidos devolvem um sentinela nao-NULL (as funcoes abaixo ignoram o ponteiro);
 * "download", "connectivity", "layout_inflater"... devolvem NULL e registram ap_unsupported. */

/* ---------------- Display / Resources.getDisplayMetrics / TypedValue ---------------- */
typedef struct { int widthPixels, heightPixels; float density, scaledDensity, xdpi, ydpi; int densityDpi; } DisplayMetrics;
void  Display_configure(int w, int h, float density);        /* padrao 480x272, density 1.0 (o jogo foi feito para dp de celular: ajuste!) */
void  Context_getDisplayMetrics(Context *c, DisplayMetrics *out);   /* getResources().getDisplayMetrics() */
/* new DisplayMetrics(): ja vem com a tela real (getRealMetrics/getMetrics(dm) do Java so preenchem isto) */
static inline DisplayMetrics *DisplayMetrics_new(void) { DisplayMetrics *m = (DisplayMetrics *)calloc(1, sizeof *m); if (m) Context_getDisplayMetrics(NULL, m); return m; }
static inline DisplayMetrics *ap_displayMetrics(void) { static DisplayMetrics dm; static int init; if (!init) { Context_getDisplayMetrics(NULL, &dm); init = 1; } return &dm; }   /* getDisplayMetrics() como objeto */
#define TypedValue_COMPLEX_UNIT_PX 0
#define TypedValue_COMPLEX_UNIT_DIP 1
#define TypedValue_COMPLEX_UNIT_SP 2
#define TypedValue_COMPLEX_UNIT_PT 3
#define TypedValue_COMPLEX_UNIT_IN 4
#define TypedValue_COMPLEX_UNIT_MM 5
float TypedValue_applyDimension(int unit, float value, const DisplayMetrics *dm);
#define Configuration_ORIENTATION_PORTRAIT 1
#define Configuration_ORIENTATION_LANDSCAPE 2
#define Configuration_UI_MODE_TYPE_NORMAL 1
#define Configuration_UI_MODE_TYPE_TELEVISION 4
int   Context_getOrientation(Context *c);                    /* sempre LANDSCAPE */
int   UiModeManager_getCurrentModeType(void);                /* NORMAL */
bool  KeyguardManager_inKeyguardRestrictedInputMode(void);   /* false */
void  Vibrator_vibrate(int ms);                              /* sem motor no PSP: no-op */
static inline void Vibrator_vibrateObj(void *v, int ms) { (void)v; Vibrator_vibrate(ms); }
bool  Vibrator_hasVibrator(void);                            /* false */

/* ---------------- Runtime / Process / permissoes / pacote ---------------- */
int64_t Runtime_maxMemory(void);       /* RAM livre do PSP (maior bloco) */
int64_t Runtime_totalMemory(void);
int64_t Runtime_freeMemory(void);
int     Runtime_availableProcessors(void);   /* 1 */
int     Process_myPid(void);
void    Process_killProcess(int pid);        /* sai para o XMB */
#define PackageManager_PERMISSION_GRANTED 0
#define PackageManager_PERMISSION_DENIED (-1)
int     Context_checkSelfPermission(Context *c, const char *permission);   /* sempre GRANTED */
typedef struct { char packageName[96], versionName[32]; int versionCode; } PackageInfo;
void    Context_setVersion(const char *versionName, int versionCode);
void    Context_getPackageInfo(Context *c, PackageInfo *out);

/* ---------------- StorageManager ---------------- */
const char *StorageManager_getPrimaryStorageDirectory(void);   /* "ms0:" (sem barra final, p/ "%s/Documents/...") */

/* ---------------- InputManager / InputDevice ---------------- */
#define InputDevice_SOURCE_GAMEPAD  0x00000401
#define InputDevice_SOURCE_JOYSTICK 0x01000010
#define InputDevice_SOURCE_DPAD     0x00000201
#define InputDevice_SOURCE_TOUCHSCREEN 0x00001002
typedef struct { int id; char name[24]; int sources; } InputDevice;
typedef struct { float min, max, flat, fuzz, range; } InputDevice_MotionRange;
int  InputManager_getInputDeviceIds(int32_t *ids, int max);              /* 1 dispositivo: o proprio PSP (id 1) */
bool InputManager_getInputDevice(int id, InputDevice *out);
InputDevice_MotionRange *InputDevice_getMotionRange(const InputDevice *d, int axis, int source, InputDevice_MotionRange *out);   /* NULL se o eixo nao existe */
int  InputDevice_getSources(const InputDevice *d);

/* ---------------- Uri / ContentResolver / ParcelFileDescriptor ---------------- */
Uri  *ContentUris_withAppendedId(const Uri *u, int64_t id);
/* file:// e caminhos crus funcionam; content:// (MediaStore/SAF) -> NULL + ap_unsupported. Fechar com fclose. */
FILE *ContentResolver_openInputStream(const Uri *u);
FILE *ContentResolver_openOutputStream(const Uri *u, bool append);
/* new AssetFileDescriptor(ParcelFileDescriptor.dup(new FileInputStream(path).getFD()), 0, -1) */
bool  AssetFileDescriptor_fromPath(const char *path, AssetFileDescriptor *out);    /* fechar com AssetFileDescriptor_close */

/* ---------------- Arquivos (substitui SAF/MediaStore e java.io.File basico) ---------------- */
bool   Fs_exists(const char *path);
bool   Fs_isDirectory(const char *path);
int64_t Fs_length(const char *path);                 /* -1 se nao existe */
bool   Fs_mkdirs(const char *path);                  /* cria toda a cadeia; true se ja existe */
bool   Fs_delete(const char *path);                  /* arquivo ou pasta vazia */
bool   Fs_deleteRecursive(const char *path);
bool   Fs_copyFile(const char *src, const char *dst);          /* cria pastas pai do destino */
bool   Fs_copyDirectory(const char *src, const char *dst);     /* recursivo */
bool   Fs_moveFile(const char *src, const char *dst);          /* rename; se falhar, copia+apaga */
bool   Fs_moveDirectory(const char *src, const char *dst);
bool   Fs_isDirectoryNotEmpty(const char *path);
char **Fs_list(const char *path, int *count);                  /* nomes ordenados; liberar com AssetManager_freeList */
char  *Fs_join(char *out, size_t n, const char *a, const char *b);
/* FileAccessHelper.copyFileFromFullPublicPath / copyFolderFromFullPublicPath: "Documents/TFTB/x" sob o
 * armazenamento externo -> pasta de cache do app. */
bool   FileAccess_copyFileFromPublicPath(Context *c, const char *relPath);
bool   FileAccess_copyFolderFromPublicPath(Context *c, const char *relFolder);
#endif
