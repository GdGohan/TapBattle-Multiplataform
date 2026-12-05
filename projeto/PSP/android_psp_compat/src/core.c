#include <time.h>
#include "android_psp.h"
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <dirent.h>
#include <sys/stat.h>

#ifdef __PSP__
#define AP_EXT_ROOT "ms0:/"
#else
#define AP_EXT_ROOT "./sdcard/"
#endif

void ap_unsupported(const char *what) { Log_wf("AndroidPSP", "API sem suporte no PSP: %s", what); }

/* ---------------- Log ---------------- */
static int log_emit(int level, const char *tag, const char *msg) {
  ap_plat_log(level, tag ? tag : "?", msg ? msg : "(null)");
  return 0;
}
int Log_e(const char *t, const char *m) { return log_emit(LOG_ERROR, t, m); }
int Log_w(const char *t, const char *m) { return log_emit(LOG_WARN, t, m); }
int Log_i(const char *t, const char *m) { return log_emit(LOG_INFO, t, m); }
#define LOGF(LEVEL) char buf[512]; va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap); return log_emit(LEVEL, tag, buf);
int Log_ef(const char *tag, const char *fmt, ...) { LOGF(LOG_ERROR) }
int Log_wf(const char *tag, const char *fmt, ...) { LOGF(LOG_WARN) }
int Log_if(const char *tag, const char *fmt, ...) { LOGF(LOG_INFO) }

int64_t SystemClock_uptimeMillis(void) { return ap_plat_ticks_ms(); }
/* System.currentTimeMillis/nanoTime do j2c (antes stubs que devolviam 0): relogio monotono ancorado na hora real na 1a chamada. */
int64_t J2C_millis(void) {
  static int64_t base = -1;
  int64_t up = ap_plat_ticks_ms();
  if (base < 0) base = (int64_t)time(NULL) * 1000 - up;
  return base + up;
}
int64_t J2C_nanos(void) { return ap_plat_ticks_ms() * 1000000LL; }

/* ---------------- Handler / Looper ---------------- */
struct Looper { int dummy; };
struct Handler { Looper *looper; HandlerCallback cb; void *cbUser; };
typedef struct LTask {
  Handler *h; Runnable run; void *user; int64_t due; uint32_t seq;
  bool isMsg; Message msg; struct LTask *next;
} LTask;
static Looper g_main;
static LTask *g_tasks;       /* lista ordenada por (due, seq) */
static uint32_t g_seq;

Looper *Looper_getMainLooper(void) { return &g_main; }
Looper *Looper_myLooper(void)      { return &g_main; }     /* so existe a thread principal */
Handler *Handler_new(Looper *l) { Handler *h = calloc(1, sizeof *h); if (h) h->looper = l ? l : &g_main; return h; }
Handler *Handler_newWithCallback(Looper *l, HandlerCallback cb, void *u) {
  Handler *h = Handler_new(l); if (h) { h->cb = cb; h->cbUser = u; } return h;
}
static void insert_task(LTask *t) {
  ap_plat_lock();
  LTask **pp = &g_tasks;
  while (*pp && ((*pp)->due <= t->due)) pp = &(*pp)->next;   /* estavel: mesmo due => ordem de chegada */
  t->next = *pp; *pp = t;
  ap_plat_unlock();
}
void Handler_removeCallbacksAndMessages(Handler *h, void *token) { (void)token;
  ap_plat_lock();
  LTask **pp = &g_tasks;
  while (*pp) { if ((*pp)->h == h) { LTask *d = *pp; *pp = d->next; free(d); } else pp = &(*pp)->next; }
  ap_plat_unlock();
}
void Handler_free(Handler *h) { if (!h) return; Handler_removeCallbacksAndMessages(h, NULL); free(h); }
bool Handler_postDelayed(Handler *h, Runnable r, void *user, int64_t delayMs) {
  if (!h || !r) return false;
  LTask *t = calloc(1, sizeof *t); if (!t) return false;
  t->h = h; t->run = r; t->user = user; t->seq = g_seq++;
  t->due = ap_plat_ticks_ms() + (delayMs > 0 ? delayMs : 0);
  insert_task(t); return true;
}
bool Handler_post(Handler *h, Runnable r, void *user) { return Handler_postDelayed(h, r, user, 0); }
void Handler_removeCallbacks(Handler *h, Runnable r, void *user) {
  ap_plat_lock();
  LTask **pp = &g_tasks;
  while (*pp) {
    LTask *t = *pp;
    if (t->h == h && !t->isMsg && t->run == r && (user == NULL || t->user == user)) { *pp = t->next; free(t); }
    else pp = &t->next;
  }
  ap_plat_unlock();
}
bool Handler_sendMessage(Handler *h, Message m) {
  if (!h) return false;
  LTask *t = calloc(1, sizeof *t); if (!t) return false;
  t->h = h; t->isMsg = true; t->msg = m; t->seq = g_seq++; t->due = ap_plat_ticks_ms();
  insert_task(t); return true;
}
int Looper_loopOnce(void) {
  Animator_tick();                       /* anima antes de rodar as tarefas do frame */
  int n = 0; int64_t now = ap_plat_ticks_ms();
  for (;;) {
    ap_plat_lock();
    LTask *t = g_tasks;
    if (!t || t->due > now) { ap_plat_unlock(); break; }
    g_tasks = t->next;
    ap_plat_unlock();
    if (t->isMsg) { if (t->h->cb) t->h->cb(&t->msg, t->h->cbUser); }
    else t->run(t->user);
    free(t); n++;
    if (n > 4096) break;           /* protecao contra runnable que se re-posta com delay 0 */
  }
  return n;
}

/* ---------------- Environment ---------------- */
const char *Environment_getExternalStorageDirectory(void) { return AP_EXT_ROOT; }
const char *Environment_getExternalStorageState(void) { return Environment_MEDIA_MOUNTED; }
char *Environment_getExternalStoragePublicDirectory(const char *type, char *out, size_t n) {
  snprintf(out, n, "%s%s", AP_EXT_ROOT, type ? type : ""); return out;
}

/* ---------------- Context / AssetManager ---------------- */
struct AssetManager { char root[320]; };
struct Context { char base[256], pkg[96], files[300], cache[300], assets_[300]; AssetManager am; };

static void mkdir_p(const char *path) {
  char tmp[512]; snprintf(tmp, sizeof tmp, "%s", path);
  for (char *p = tmp + 1; *p; p++) if (*p == '/') { *p = 0; mkdir(tmp, 0777); *p = '/'; }
  mkdir(tmp, 0777);
}
/* Pasta de configuracoes, save e downloads. Instalacao nova: a propria assets/ (uma pasta so). Continua em files/ se ela ja existir
 * ou se assets/ for so leitura (CD, conteudo embutido). */
void ap_files_dir(const char *base, char *out, size_t n) {
  struct stat st; char p[600];
  snprintf(out, n, "%s/files", base);
  if (stat(out, &st) == 0) return;
  snprintf(p, sizeof p, "%s/assets/_w.tmp", base);
  FILE *f = fopen(p, "wb"); if (!f) return;
  bool ok = fputc(1, f) != EOF; ok = fclose(f) == 0 && ok; remove(p);
  if (ok) snprintf(out, n, "%s/assets", base);
}
Context *Context_new(const char *baseDir, const char *pkg) {
  Context *c = calloc(1, sizeof *c); if (!c) return NULL;
  snprintf(c->base, sizeof c->base, "%s", baseDir && *baseDir ? baseDir : AP_EXT_ROOT "app");
  size_t n = strlen(c->base); while (n > 1 && c->base[n-1] == '/') c->base[--n] = 0;
  snprintf(c->pkg, sizeof c->pkg, "%s", pkg ? pkg : "app");
  ap_files_dir(c->base, c->files, sizeof c->files);
  snprintf(c->cache, sizeof c->cache, "%s/cache", c->base);
  snprintf(c->assets_, sizeof c->assets_, "%s/assets", c->base);
  snprintf(c->am.root, sizeof c->am.root, "%s", c->assets_);
  mkdir_p(c->files); mkdir_p(c->cache);
  { extern void tcb_ui_defaults(const char *); tcb_ui_defaults(c->files); }
  return c;
}
void Context_free(Context *c) { free(c); }
Context *Context_getApplicationContext(Context *c) { return c; }
AssetManager *Context_getAssets(Context *c) { return &c->am; }
const char *Context_getFilesDir(Context *c) { return c->files; }
const char *Context_getCacheDir(Context *c) { return c->cache; }
const char *Context_getExternalFilesDir(Context *c) { return c->files; }
const char *Context_getPackageName(Context *c) { return c->pkg; }
bool Context_deleteFile(Context *c, const char *name) {
  char p[600]; snprintf(p, sizeof p, "%s/%s", c->files, name); return remove(p) == 0;
}
static const int g_service_sentinel = 1;
void *Context_getSystemService(Context *c, const char *name) {
  (void)c; if (name && ApSystem_isKnownService(name)) return (void *)&g_service_sentinel;
  char b[160]; snprintf(b, sizeof b, "Context.getSystemService(%s)", name ? name : "?");
  ap_unsupported(b); return NULL;
}

/* Remove "./", barras iniciais e bloqueia ".." (assets nunca saem da pasta). */
static bool asset_path(const AssetManager *am, const char *rel, char *out, size_t n) {
  while (rel && (*rel == '/' || (rel[0] == '.' && rel[1] == '/'))) rel += (*rel == '/') ? 1 : 2;
  if (!rel) rel = "";
  if (strstr(rel, "..")) return false;
  int r = snprintf(out, n, "%s%s%s", am->root, *rel ? "/" : "", rel);
  return r > 0 && (size_t)r < n;
}
FILE *AssetManager_open(AssetManager *am, const char *path) {
  char p[640]; if (!asset_path(am, path, p, sizeof p)) return NULL; return fopen(p, "rb");
}
AssetFileDescriptor *AssetManager_openFd(AssetManager *am, const char *path, void *unused) {
  (void)unused;
  AssetFileDescriptor *out = (AssetFileDescriptor *)calloc(1, sizeof(*out));
  FILE *f = AssetManager_open(am, path); if (!f) { free(out); return NULL; }
  fseek(f, 0, SEEK_END); long len = ftell(f); fseek(f, 0, SEEK_SET);
  out->fp = f; out->startOffset = 0; out->length = len;
  if (!asset_path(am, path, out->path, sizeof out->path)) out->path[0] = 0;
  return out;
}
void AssetFileDescriptor_close(AssetFileDescriptor *fd) { if (fd && fd->fp) { fclose(fd->fp); fd->fp = NULL; } }
static int cmpstr(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }
char **AssetManager_list(AssetManager *am, const char *path, int *count) {
  char p[640]; *count = 0; if (!asset_path(am, path, p, sizeof p)) return NULL;
  DIR *d = opendir(p); if (!d) return NULL;
  int cap = 16, n = 0; char **v = malloc(cap * sizeof *v);
  struct dirent *e;
  while (v && (e = readdir(d))) {
    if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
    if (n == cap) { cap *= 2; char **nv = realloc(v, cap * sizeof *v); if (!nv) break; v = nv; }
    v[n++] = strdup(e->d_name);
  }
  closedir(d);
  if (v && n > 1) qsort(v, n, sizeof *v, cmpstr);
  *count = n; return v;
}
void AssetManager_freeList(char **l, int n) { for (int i = 0; i < n; i++) free(l[i]); free(l); }
uint8_t *Stream_readAll(FILE *f, size_t *outLen) {
  /* arquivo comum: uma unica reserva do tamanho exato (o laco abaixo dobra o buffer e usa ~2-3x
   * o tamanho em pico, o que pesa muito na RAM da PSP com fontes/pacs de varios MB) */
  long cur = ftell(f);
  if (cur >= 0 && fseek(f, 0, SEEK_END) == 0) {
    long end = ftell(f); fseek(f, cur, SEEK_SET);
    if (end >= cur) {
      size_t n = (size_t)(end - cur); uint8_t *b = malloc(n ? n : 1);
      if (!b) return NULL;
      size_t got = n ? fread(b, 1, n, f) : 0;
      if (outLen) *outLen = got; return b;
    }
  }
  size_t cap = 4096, len = 0; uint8_t *buf = malloc(cap);
  while (buf) {
    if (len == cap) { cap *= 2; uint8_t *nb = realloc(buf, cap); if (!nb) { free(buf); return NULL; } buf = nb; }
    size_t r = fread(buf + len, 1, cap - len, f); if (r == 0) break; len += r;
  }
  if (outLen) *outLen = len; return buf;
}

/* ---------------- SharedPreferences (arquivo texto "chave=valor", \n escapado) ---------------- */
typedef struct { char *k, *v; } Kv;
struct SharedPreferences { char path[600]; Kv *e; int n, cap; };
static Kv *kv_find(SharedPreferences *p, const char *k) {
  for (int i = 0; i < p->n; i++) if (!strcmp(p->e[i].k, k)) return &p->e[i];
  return NULL;
}
static void kv_put(SharedPreferences *p, const char *k, const char *v) {
  Kv *e = kv_find(p, k);
  if (e) { free(e->v); e->v = strdup(v); return; }
  if (p->n == p->cap) { p->cap = p->cap ? p->cap * 2 : 16; p->e = realloc(p->e, p->cap * sizeof *p->e); }
  p->e[p->n].k = strdup(k); p->e[p->n].v = strdup(v); p->n++;
}
static void unesc(char *s) {
  char *w = s; for (char *r = s; *r; r++) {
    if (*r == '\\' && r[1] == 'n') { *w++ = '\n'; r++; } else if (*r == '\\' && r[1] == '\\') { *w++ = '\\'; r++; } else *w++ = *r;
  } *w = 0;
}
SharedPreferences *SharedPreferences_open(Context *c, const char *name) {
  SharedPreferences *p = calloc(1, sizeof *p); if (!p) return NULL;
  snprintf(p->path, sizeof p->path, "%s/%s.prefs", c->files, name ? name : "default");
  FILE *f = fopen(p->path, "rb");
  if (f) {
    char line[2048];
    while (fgets(line, sizeof line, f)) {
      size_t l = strlen(line); while (l && (line[l-1] == '\n' || line[l-1] == '\r')) line[--l] = 0;
      char *eq = strchr(line, '='); if (!eq || eq == line) continue;
      *eq = 0; unesc(eq + 1); kv_put(p, line, eq + 1);
    }
    fclose(f);
  }
  return p;
}
const char *SharedPreferences_getString(SharedPreferences *p, const char *k, const char *def) {
  Kv *e = kv_find(p, k); return e ? e->v : def;
}
int SharedPreferences_getInt(SharedPreferences *p, const char *k, int def) {
  Kv *e = kv_find(p, k); return e ? (int)strtol(e->v, NULL, 10) : def;
}
bool SharedPreferences_getBoolean(SharedPreferences *p, const char *k, bool def) {
  Kv *e = kv_find(p, k); return e ? (!strcmp(e->v, "true") || !strcmp(e->v, "1")) : def;
}
float SharedPreferences_getFloat(SharedPreferences *p, const char *k, float def) {
  Kv *e = kv_find(p, k); return e ? strtof(e->v, NULL) : def;
}
void SharedPreferences_putString(SharedPreferences *p, const char *k, const char *v) { kv_put(p, k, v ? v : ""); }
void SharedPreferences_putInt(SharedPreferences *p, const char *k, int v) { char b[32]; snprintf(b, sizeof b, "%d", v); kv_put(p, k, b); }
void SharedPreferences_putBoolean(SharedPreferences *p, const char *k, bool v) { kv_put(p, k, v ? "true" : "false"); }
void SharedPreferences_putFloat(SharedPreferences *p, const char *k, float v) { char b[48]; snprintf(b, sizeof b, "%.9g", v); kv_put(p, k, b); }
void SharedPreferences_remove(SharedPreferences *p, const char *k) {
  Kv *e = kv_find(p, k); if (!e) return;
  free(e->k); free(e->v); *e = p->e[--p->n];
}
bool SharedPreferences_apply(SharedPreferences *p) {
  char tmp[640]; snprintf(tmp, sizeof tmp, "%s.tmp", p->path);
  FILE *f = fopen(tmp, "wb"); if (!f) return false;
  for (int i = 0; i < p->n; i++) {
    fputs(p->e[i].k, f); fputc('=', f);
    for (const char *s = p->e[i].v; *s; s++) { if (*s == '\n') fputs("\\n", f); else if (*s == '\\') fputs("\\\\", f); else if (*s != '\r') fputc(*s, f); }
    fputc('\n', f);
  }
  if (fclose(f) != 0) return false;
  remove(p->path);                       /* rename() nao sobrescreve em alguns FS do PSP */
  return rename(tmp, p->path) == 0;
}
void SharedPreferences_close(SharedPreferences *p) {
  if (!p) return;
  for (int i = 0; i < p->n; i++) { free(p->e[i].k); free(p->e[i].v); }
  free(p->e); free(p);
}

/* ---------------- Uri ---------------- */
Uri *Uri_parse(const char *s) { static Uri u; snprintf(u.s, sizeof u.s, "%s", s ? s : ""); return &u; }
Uri *Uri_fromFile(const char *path) { static Uri u; snprintf(u.s, sizeof u.s, "file://%s", path ? path : ""); return &u; }
const char *Uri_toString(const Uri *u) { return u->s; }
bool Uri_getScheme(const Uri *u, char *out, size_t n) {
  const char *c = strstr(u->s, "://"); if (!c || (size_t)(c - u->s) >= n) return false;
  memcpy(out, u->s, c - u->s); out[c - u->s] = 0; return true;
}
const char *Uri_getPath(const Uri *u) { const char *c = strstr(u->s, "://"); return c ? c + 3 : u->s; }

/* ---------------- Base64 ---------------- */
static const char B64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
uint8_t *Base64_decode(const char *s, int flags, size_t *outLen) {
  (void)flags; size_t n = strlen(s); uint8_t *out = malloc(n / 4 * 3 + 3); if (!out) return NULL;
  size_t o = 0; uint32_t acc = 0; int bits = 0;
  for (size_t i = 0; i < n; i++) {
    char ch = s[i]; const char *p;
    if (ch == '=') break;
    if (ch == '-') ch = '+'; else if (ch == '_') ch = '/';          /* URL_SAFE tolerado */
    if (!(p = strchr(B64, ch)) || !ch) continue;                      /* ignora \n e espacos */
    acc = (acc << 6) | (uint32_t)(p - B64); bits += 6;
    if (bits >= 8) { bits -= 8; out[o++] = (uint8_t)((acc >> bits) & 0xFF); }
  }
  if (outLen) *outLen = o; return out;
}
char *Base64_encodeToString(const uint8_t *d, size_t n, int flags) {
  (void)flags; char *o = malloc((n + 2) / 3 * 4 + 1); if (!o) return NULL; size_t k = 0;
  for (size_t i = 0; i < n; i += 3) {
    uint32_t v = d[i] << 16 | (i + 1 < n ? d[i+1] << 8 : 0) | (i + 2 < n ? d[i+2] : 0);
    o[k++] = B64[v >> 18 & 63]; o[k++] = B64[v >> 12 & 63];
    o[k++] = i + 1 < n ? B64[v >> 6 & 63] : '='; o[k++] = i + 2 < n ? B64[v & 63] : '=';
  }
  o[k] = 0; return o;
}

/* ---------------- Toast ---------------- */
static char g_toast[160]; static int64_t g_toast_until;
Toast *Toast_makeText(Context *c, const char *text, int duration) {
  (void)c; static Toast t; snprintf(t.text, sizeof t.text, "%s", text ? text : ""); t.duration = duration; return &t;
}
void Toast_show(Toast *t) {
  snprintf(g_toast, sizeof g_toast, "%s", t->text);
  g_toast_until = ap_plat_ticks_ms() + (t->duration == Toast_LENGTH_LONG ? 3500 : 2000);
  Log_if("Toast", t->text);
}
const char *Toast_current(void) { return (g_toast[0] && ap_plat_ticks_ms() < g_toast_until) ? g_toast : NULL; }
