#include "android_psp.h"
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>

/* ---------------- servicos ---------------- */
bool ApSystem_isKnownService(const char *n) {
  static const char *k[] = { "storage", "audio", "input", "uimode", "window", "activity", "keyguard", "vibrator" };
  for (size_t i = 0; i < sizeof k / sizeof *k; i++) if (!strcmp(n, k[i])) return true; return false;
}

/* ---------------- display ---------------- */
static DisplayMetrics g_dm = { 480, 272, 1.f, 1.f, 130.f, 130.f, 160 };
void Display_configure(int w, int h, float density) {
  if (w > 0) g_dm.widthPixels = w; if (h > 0) g_dm.heightPixels = h;
  if (density > 0) { g_dm.density = g_dm.scaledDensity = density; g_dm.densityDpi = (int)(160.f * density + .5f); g_dm.xdpi = g_dm.ydpi = 160.f * density; }
}
void Context_getDisplayMetrics(Context *c, DisplayMetrics *o) { (void)c; *o = g_dm; }
float TypedValue_applyDimension(int unit, float v, const DisplayMetrics *dm) {
  switch (unit) {
    case TypedValue_COMPLEX_UNIT_DIP: return v * dm->density;
    case TypedValue_COMPLEX_UNIT_SP: return v * dm->scaledDensity;
    case TypedValue_COMPLEX_UNIT_PT: return v * dm->xdpi * (1.f / 72.f);
    case TypedValue_COMPLEX_UNIT_IN: return v * dm->xdpi;
    case TypedValue_COMPLEX_UNIT_MM: return v * dm->xdpi * (1.f / 25.4f);
    default: return v;
  }
}
int Context_getOrientation(Context *c) { (void)c; return Configuration_ORIENTATION_LANDSCAPE; }
int UiModeManager_getCurrentModeType(void) { return Configuration_UI_MODE_TYPE_NORMAL; }
bool KeyguardManager_inKeyguardRestrictedInputMode(void) { return false; }
void Vibrator_vibrate(int ms) { (void)ms; }
bool Vibrator_hasVibrator(void) { return false; }

/* ---------------- runtime / processo / pacote ---------------- */
int64_t Runtime_maxMemory(void) { return ap_plat_free_memory(); }
int64_t Runtime_totalMemory(void) { return ap_plat_free_memory(); }
int64_t Runtime_freeMemory(void) { return ap_plat_free_memory(); }
int Runtime_availableProcessors(void) { return 1; }
int Process_myPid(void) { return 1; }
void Process_killProcess(int pid) { (void)pid; ap_plat_exit(); }
int Context_checkSelfPermission(Context *c, const char *p) { (void)c; (void)p; return PackageManager_PERMISSION_GRANTED; }
static char g_vname[32] = "1.0"; static int g_vcode = 1;
void Context_setVersion(const char *n, int code) { snprintf(g_vname, sizeof g_vname, "%s", n ? n : ""); g_vcode = code; }
void Context_getPackageInfo(Context *c, PackageInfo *o) {
  memset(o, 0, sizeof *o); snprintf(o->packageName, sizeof o->packageName, "%s", Context_getPackageName(c)); snprintf(o->versionName, sizeof o->versionName, "%s", g_vname); o->versionCode = g_vcode;
}
const char *StorageManager_getPrimaryStorageDirectory(void) {
#ifdef __PSP__
  return "ms0:";
#else
  return "./sdcard";
#endif
}

/* ---------------- entrada ---------------- */
int InputManager_getInputDeviceIds(int32_t *ids, int max) { if (max > 0) ids[0] = 1; return 1; }
static void pad_dev(InputDevice *d) { d->id = 1; snprintf(d->name, sizeof d->name, "PSP"); d->sources = InputDevice_SOURCE_GAMEPAD | InputDevice_SOURCE_JOYSTICK | InputDevice_SOURCE_DPAD; }
bool InputManager_getInputDevice(int id, InputDevice *o) { if (id != 1) return false; pad_dev(o); return true; }
int InputDevice_getSources(const InputDevice *d) { return d->sources; }
InputDevice_MotionRange *InputDevice_getMotionRange(const InputDevice *d, int axis, int source, InputDevice_MotionRange *o) {
  static InputDevice_MotionRange r;
  (void)d; (void)source;
  if (axis == MotionEvent_AXIS_X || axis == MotionEvent_AXIS_Y) { r = (InputDevice_MotionRange){ -1.f, 1.f, 0.12f, 0.f, 2.f }; if (o) *o = r; return &r; }
  if (axis == MotionEvent_AXIS_HAT_X || axis == MotionEvent_AXIS_HAT_Y) { r = (InputDevice_MotionRange){ -1.f, 1.f, 0.f, 0.f, 2.f }; if (o) *o = r; return &r; }
  return NULL;                                  /* PSP nao tem Z/RZ nem gatilhos analogicos */
}

/* ---------------- Uri / content ---------------- */
Uri *ContentUris_withAppendedId(const Uri *u, int64_t id) { static Uri r; snprintf(r.s, sizeof r.s, "%s/%lld", u->s, (long long)id); return &r; }
static bool uri_path(const Uri *u, const char **p) {
  if (!strncmp(u->s, "content://", 10)) { ap_unsupported("ContentResolver com content:// (MediaStore/SAF): use caminhos de arquivo"); return false; }
  *p = Uri_getPath(u); return true;
}
FILE *ContentResolver_openInputStream(const Uri *u) { const char *p; return uri_path(u, &p) ? fopen(p, "rb") : NULL; }
FILE *ContentResolver_openOutputStream(const Uri *u, bool app) { const char *p; return uri_path(u, &p) ? fopen(p, app ? "ab" : "wb") : NULL; }
bool AssetFileDescriptor_fromPath(const char *path, AssetFileDescriptor *o) {
  FILE *f = fopen(path, "rb"); if (!f) return false; fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
  o->fp = f; o->startOffset = 0; o->length = n; return true;
}

/* ---------------- Fs ---------------- */
bool Fs_exists(const char *p) { struct stat st; return stat(p, &st) == 0; }
bool Fs_isDirectory(const char *p) { struct stat st; return stat(p, &st) == 0 && S_ISDIR(st.st_mode); }
int64_t Fs_length(const char *p) { struct stat st; return stat(p, &st) == 0 ? (int64_t)st.st_size : -1; }
char *Fs_join(char *o, size_t n, const char *a, const char *b) {
  size_t la = strlen(a); while (*b == '/') b++;
  snprintf(o, n, "%s%s%s", a, (la && a[la - 1] != '/' && *b) ? "/" : "", b); return o;
}
bool Fs_mkdirs(const char *path) {
  char t[512]; if (snprintf(t, sizeof t, "%s", path) >= (int)sizeof t) return false;
  size_t n = strlen(t); while (n > 1 && t[n - 1] == '/') t[--n] = 0;
  for (char *p = t + 1; *p; p++) if (*p == '/') { *p = 0; if (!Fs_isDirectory(t)) mkdir(t, 0777); *p = '/'; }
  if (!Fs_isDirectory(t) && mkdir(t, 0777) != 0 && !Fs_isDirectory(t)) return false; return true;
}
bool Fs_delete(const char *p) { return Fs_isDirectory(p) ? rmdir(p) == 0 : remove(p) == 0; }
char **Fs_list(const char *p, int *n) {
  *n = 0;
  DIR *d = opendir(p); if (!d) return NULL; int cap = 16; char **v = malloc(cap * sizeof *v); struct dirent *e;
  while (v && (e = readdir(d))) {
    if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
    if (*n == cap) { cap *= 2; char **nv = realloc(v, cap * sizeof *v); if (!nv) break; v = nv; } v[(*n)++] = strdup(e->d_name);
  }
  closedir(d);
  for (int i = 1; i < *n; i++) { char *k = v[i]; int j = i - 1; while (j >= 0 && strcmp(v[j], k) > 0) { v[j + 1] = v[j]; j--; } v[j + 1] = k; }   /* insercao: listas pequenas */
  return v;
}
bool Fs_isDirectoryNotEmpty(const char *p) { int n; char **l = Fs_list(p, &n); bool r = n > 0; if (l) AssetManager_freeList(l, n); return r; }
bool Fs_deleteRecursive(const char *p) {
  if (!Fs_exists(p)) return true;
  if (Fs_isDirectory(p)) {
    int n; char **l = Fs_list(p, &n); bool ok = true;
    for (int i = 0; i < n; i++) { char c[600]; Fs_join(c, sizeof c, p, l[i]); ok &= Fs_deleteRecursive(c); }
    if (l) AssetManager_freeList(l, n); return rmdir(p) == 0 && ok;
  }
  return remove(p) == 0;
}
bool Fs_copyFile(const char *src, const char *dst) {
  FILE *in = fopen(src, "rb"); if (!in) return false;
  char dir[512]; snprintf(dir, sizeof dir, "%s", dst); char *sl = strrchr(dir, '/'); if (sl && sl != dir) { *sl = 0; Fs_mkdirs(dir); }
  FILE *out = fopen(dst, "wb"); if (!out) { fclose(in); return false; }
  static uint8_t buf[32768]; bool ok = true; size_t n;                      /* estatico: nao estoura a pilha de 64 KB das threads do PSP */
  ap_plat_lock();
  while ((n = fread(buf, 1, sizeof buf, in)) > 0) if (fwrite(buf, 1, n, out) != n) { ok = false; break; }
  ap_plat_unlock();
  fclose(in); if (fclose(out) != 0) ok = false; if (!ok) remove(dst); return ok;
}
bool Fs_copyDirectory(const char *src, const char *dst) {
  if (!Fs_isDirectory(src) || !Fs_mkdirs(dst)) return false;
  int n; char **l = Fs_list(src, &n); bool ok = true;
  for (int i = 0; i < n; i++) {
    char a[600], b[600]; Fs_join(a, sizeof a, src, l[i]); Fs_join(b, sizeof b, dst, l[i]);
    ok &= Fs_isDirectory(a) ? Fs_copyDirectory(a, b) : Fs_copyFile(a, b);
  }
  if (l) AssetManager_freeList(l, n); return ok;
}
bool Fs_moveFile(const char *src, const char *dst) {
  char dir[512]; snprintf(dir, sizeof dir, "%s", dst); char *sl = strrchr(dir, '/'); if (sl && sl != dir) { *sl = 0; Fs_mkdirs(dir); }
  remove(dst);                                                             /* rename() nao sobrescreve em alguns FS do PSP */
  if (rename(src, dst) == 0) return true;
  return Fs_copyFile(src, dst) && remove(src) == 0;
}
bool Fs_moveDirectory(const char *src, const char *dst) {
  if (!Fs_exists(dst) && rename(src, dst) == 0) return true;
  return Fs_copyDirectory(src, dst) && Fs_deleteRecursive(src);
}
bool FileAccess_copyFileFromPublicPath(Context *c, const char *rel) {
  char src[600], name[300]; Fs_join(src, sizeof src, StorageManager_getPrimaryStorageDirectory(), rel);
  const char *bn = strrchr(rel, '/'); bn = bn ? bn + 1 : rel; Fs_join(name, sizeof name, Context_getCacheDir(c), bn);
  if (!Fs_exists(src)) { Log_ef("FileAccess", "Arquivo nao encontrado: %s", rel); return false; }
  return Fs_copyFile(src, name);
}
bool FileAccess_copyFolderFromPublicPath(Context *c, const char *rel) {
  char src[600], dst[600]; Fs_join(src, sizeof src, StorageManager_getPrimaryStorageDirectory(), rel); Fs_join(dst, sizeof dst, Context_getCacheDir(c), rel);
  if (!Fs_isDirectory(src)) { Log_ef("FileAccess", "Pasta nao encontrada: %s", rel); return false; }
  return Fs_copyDirectory(src, dst);
}
