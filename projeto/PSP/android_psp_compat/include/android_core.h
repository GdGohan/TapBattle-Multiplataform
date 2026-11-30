#ifndef ANDROID_CORE_H
#define ANDROID_CORE_H
/* android.util.Log, android.os.*, android.content.*, android.net.Uri, android.util.Base64 ... */

/* ---------------- android.util.Log ---------------- */
enum { LOG_ERROR = 6, LOG_WARN = 5, LOG_INFO = 4 };
int Log_e(const char *tag, const char *msg);
int Log_w(const char *tag, const char *msg);
int Log_i(const char *tag, const char *msg);
int Log_ef(const char *tag, const char *fmt, ...);   /* extensao printf */
int Log_wf(const char *tag, const char *fmt, ...);
int Log_if(const char *tag, const char *fmt, ...);

/* ---------------- android.os.SystemClock / Build ---------------- */
int64_t SystemClock_uptimeMillis(void);
#define Build_VERSION_SDK_INT   0   /* 0 => caminhos "legados"; nenhum VERSION_CODES.* e atingido */
#define Build_MODEL             "PSP"

/* ---------------- android.os.Handler / Looper ----------------
 * Fila de mensagens de thread unica. O loop principal deve chamar
 * Looper_loopOnce() uma vez por frame (executa tudo que estiver vencido).
 * Pode-se postar de outras threads (protegido por ap_plat_lock). */
typedef void (*Runnable)(void *user);
typedef struct Looper  Looper;
typedef struct Message { int what, arg1, arg2; void *obj; } Message;
typedef void (*HandlerCallback)(Message *msg, void *user);
typedef struct Handler Handler;

Looper  *Looper_getMainLooper(void);
Looper  *Looper_myLooper(void);
Handler *Handler_new(Looper *looper);                       /* new Handler(Looper) */
Handler *Handler_newWithCallback(Looper *l, HandlerCallback cb, void *user);
void     Handler_free(Handler *h);
bool     Handler_post(Handler *h, Runnable r, void *user);
bool     Handler_postDelayed(Handler *h, Runnable r, void *user, int64_t delayMs);
static inline bool Handler_postDelayedCompat(Handler *h, Runnable r, int64_t delayMs, void *unused) { return Handler_postDelayed(h, r, unused, delayMs); }
void     Handler_removeCallbacks(Handler *h, Runnable r, void *user);   /* user==NULL => qualquer user */
/* removeCallbacksAndMessages(token): token NULL = tudo (o unico uso no jogo). Mensagens com token nao existem aqui. */
void     Handler_removeCallbacksAndMessages(Handler *h, void *token);
bool     Handler_sendMessage(Handler *h, Message m);
int      Looper_loopOnce(void);       /* retorna quantas tarefas executou */

/* ---------------- android.os.Environment ---------------- */
#define Environment_DIRECTORY_DOWNLOADS "Download"
#define Environment_DIRECTORY_DOCUMENTS "Documents"
#define Environment_DIRECTORY_PICTURES  "Pictures"
#define Environment_DIRECTORY_MUSIC     "Music"
#define Environment_DIRECTORY_MOVIES    "Movies"
#define Environment_MEDIA_MOUNTED       "mounted"
const char *Environment_getExternalStorageDirectory(void);     /* "ms0:/" no PSP */
const char *Environment_getExternalStorageState(void);
/* Preenche out com <ext>/<tipo>. Retorna out. */
char *Environment_getExternalStoragePublicDirectory(const char *type, char *out, size_t n);

/* ---------------- android.content.Context / AssetManager ---------------- */
typedef struct Context Context;
typedef struct AssetManager AssetManager;
typedef struct { FILE *fp; long startOffset; long length; char path[640]; } AssetFileDescriptor;   /* path: caminho resolvido (BGM reabre o arquivo por ele) */

/* Cria o contexto: baseDir = pasta do app (ex.: "ms0:/PSP/GAME/TCB"). Subpastas
 * assets/, files/, cache/ sao usadas. */
Context      *Context_new(const char *baseDir, const char *packageName);
void          Context_free(Context *c);
Context      *Context_getApplicationContext(Context *c);
AssetManager *Context_getAssets(Context *c);
const char   *Context_getFilesDir(Context *c);
const char   *Context_getCacheDir(Context *c);
const char   *Context_getExternalFilesDir(Context *c);
static inline const char *Context_getExternalFilesDirWithType(Context *c, void *type) { (void)type; return Context_getExternalFilesDir(c); }
const char   *Context_getPackageName(Context *c);
bool          Context_deleteFile(Context *c, const char *name);
/* getSystemService / getResources / getContentResolver / getPackageManager:
 * sem equivalente (devolvem NULL) - ver UNSUPPORTED.md */
void         *Context_getSystemService(Context *c, const char *name);
bool          ApSystem_isKnownService(const char *name);     /* storage, audio, input, uimode, window, activity, keyguard, vibrator */

/* AssetManager.open() -> FILE* (fechar com fclose). NULL se nao existir. */
FILE *AssetManager_open(AssetManager *am, const char *path);
AssetFileDescriptor *AssetManager_openFd(AssetManager *am, const char *path, void *unused);
static inline AssetFileDescriptor *AssetManager_openFdObj(AssetManager *am, const char *path, void *unused) { return AssetManager_openFd(am, path, unused); }
void  AssetFileDescriptor_close(AssetFileDescriptor *fd);
/* AssetManager.list(): devolve array de strings alocado (liberar com AssetManager_freeList). */
char **AssetManager_list(AssetManager *am, const char *path, int *count);
void   AssetManager_freeList(char **list, int count);
/* Le um FILE* inteiro (InputStream.readAllBytes). Liberar com free(). */
uint8_t *Stream_readAll(FILE *f, size_t *outLen);

/* ---------------- android.content.SharedPreferences ---------------- */
typedef struct SharedPreferences SharedPreferences;
SharedPreferences *SharedPreferences_open(Context *c, const char *name);   /* getSharedPreferences */
const char *SharedPreferences_getString(SharedPreferences *p, const char *key, const char *def);
int         SharedPreferences_getInt(SharedPreferences *p, const char *key, int def);
bool        SharedPreferences_getBoolean(SharedPreferences *p, const char *key, bool def);
float       SharedPreferences_getFloat(SharedPreferences *p, const char *key, float def);
/* Editor: putX() altera memoria; apply()/commit() gravam em disco. */
void SharedPreferences_putString(SharedPreferences *p, const char *key, const char *v);
void SharedPreferences_putInt(SharedPreferences *p, const char *key, int v);
void SharedPreferences_putBoolean(SharedPreferences *p, const char *key, bool v);
void SharedPreferences_putFloat(SharedPreferences *p, const char *key, float v);
void SharedPreferences_remove(SharedPreferences *p, const char *key);
bool SharedPreferences_apply(SharedPreferences *p);
void SharedPreferences_close(SharedPreferences *p);

/* ---------------- android.net.Uri ---------------- */
typedef struct { char s[512]; } Uri;
Uri        *Uri_fromFile(const char *path);        /* "file://<path>" */
Uri        *Uri_parse(const char *s);
const char *Uri_toString(const Uri *u);
bool        Uri_getScheme(const Uri *u, char *out, size_t n);
const char *Uri_getPath(const Uri *u);             /* caminho sem "file://" */

/* ---------------- android.util.Base64 ---------------- */
#define Base64_DEFAULT 0
uint8_t *Base64_decode(const char *s, int flags, size_t *outLen);   /* free() */
char    *Base64_encodeToString(const uint8_t *d, size_t n, int flags);

/* ---------------- android.widget.Toast ----------------
 * Sem UI de widgets: o texto fica numa fila e vai para o log. O jogo pode
 * desenhar Toast_current() sobre o frame. */
#define Toast_LENGTH_SHORT 0
#define Toast_LENGTH_LONG  1
typedef struct { char text[160]; int duration; } Toast;
Toast      *Toast_makeText(Context *c, const char *text, int duration);
void        Toast_show(Toast *t);
const char *Toast_current(void);       /* NULL se expirou */
#endif
