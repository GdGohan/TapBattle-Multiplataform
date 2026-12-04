/* tcb_http.c - ver tcb_http.h. Windows: WinHTTP. Linux: libcurl do sistema. macOS/iOS: http_apple.m. Android: TcbHttp.java. Navegador: XMLHttpRequest. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tcb_http.h"

#define MAX_BYTES (64u << 20)                             /* maior .pac aceito */
typedef struct { uint8_t *p; size_t n, cap; } Buf;
static int put(Buf *b, const void *d, size_t n) {
  if (b->n + n > MAX_BYTES) return 0;
  if (b->n + n > b->cap) { size_t c = (b->n + n) * 2 + 4096; uint8_t *q = (uint8_t *)realloc(b->p, c); if (!q) return 0; b->p = q; b->cap = c; }
  memcpy(b->p + b->n, d, n); b->n += n; return 1;
}
static uint8_t *finish(Buf *b, int ok, size_t *len) {
  if (!ok || b->n == 0) { free(b->p); *len = 0; return NULL; }
  *len = b->n; return b->p;
}

#if defined(_WIN32) || defined(__ANDROID__) || defined(TCB_CAM_APPLE) || (defined(__linux__) && defined(AP_SDL) && !defined(__EMSCRIPTEN__))
#define HAS_DL 1                                           /* o navegador fica fora: os arquivos baixados nao sobrevivem a pagina */
#endif

#if defined(_WIN32)
#undef UUID_DEFINED
#include <windows.h>
#include <winhttp.h>
#define FN(n) static __typeof__(n) *p##n
FN(WinHttpOpen); FN(WinHttpSetTimeouts); FN(WinHttpCrackUrl); FN(WinHttpConnect); FN(WinHttpOpenRequest); FN(WinHttpSendRequest);
FN(WinHttpReceiveResponse); FN(WinHttpQueryHeaders); FN(WinHttpReadData); FN(WinHttpCloseHandle);
void tcb_http_prepare(void) {
  HMODULE m = pWinHttpOpen ? NULL : LoadLibraryA("winhttp.dll"); if (!m) return;
#define GET(n) p##n = (__typeof__(n) *)GetProcAddress(m, #n)
  GET(WinHttpSetTimeouts); GET(WinHttpCrackUrl); GET(WinHttpConnect); GET(WinHttpOpenRequest); GET(WinHttpSendRequest);
  GET(WinHttpReceiveResponse); GET(WinHttpQueryHeaders); GET(WinHttpReadData); GET(WinHttpCloseHandle); GET(WinHttpOpen);
}
uint8_t *tcb_http_get(const char *url, size_t *len) {
  WCHAR w[1024], host[256]; URL_COMPONENTS u; Buf b = { 0 }; int ok = 0; HINTERNET s = NULL, c = NULL, r = NULL; DWORD st = 0, sz = sizeof st, got = 0;
  *len = 0; if (!pWinHttpOpen || !MultiByteToWideChar(CP_UTF8, 0, url, -1, w, 1024)) return NULL;
  memset(&u, 0, sizeof u); u.dwStructSize = sizeof u; u.lpszHostName = host; u.dwHostNameLength = 256; u.dwUrlPathLength = (DWORD)-1;
  if (!pWinHttpCrackUrl(w, 0, 0, &u)) return NULL;
  if ((s = pWinHttpOpen(L"Mozilla/5.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, NULL, NULL, 0)) && pWinHttpSetTimeouts(s, 8000, 8000, 8000, 8000) &&
      (c = pWinHttpConnect(s, host, u.nPort, 0)) &&
      (r = pWinHttpOpenRequest(c, L"GET", u.lpszUrlPath, NULL, NULL, NULL, u.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0)) &&
      pWinHttpSendRequest(r, NULL, 0, NULL, 0, 0, 0) && pWinHttpReceiveResponse(r, NULL) &&
      pWinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, NULL, &st, &sz, NULL) && st == 200) {
    static const DWORD N = 16384; char *t = (char *)malloc(N);
    while (t && (ok = pWinHttpReadData(r, t, N, &got)) && got > 0) if (!put(&b, t, got)) { ok = 0; break; }
    free(t);
  }
  if (r) pWinHttpCloseHandle(r);
  if (c) pWinHttpCloseHandle(c);
  if (s) pWinHttpCloseHandle(s);
  return finish(&b, ok, len);
}

#elif defined(__EMSCRIPTEN__)
#include <emscripten.h>
void tcb_http_prepare(void) {}
EM_JS(int, js_http_get, (const char *url), {              /* roda num worker (pthread), onde o XHR sincrono com arraybuffer e permitido */
  try {
    var x = new XMLHttpRequest(); x.open('GET', UTF8ToString(url), false); x.responseType = 'arraybuffer'; x.send();
    if (x.status != 200) return 0;
    globalThis.tcbHttp = new Uint8Array(x.response); return globalThis.tcbHttp.length;
  } catch (e) { return 0; }
});
EM_JS(void, js_http_copy, (uint8_t *p), { HEAPU8.set(globalThis.tcbHttp, p); globalThis.tcbHttp = null; });
uint8_t *tcb_http_get(const char *url, size_t *len) {
  int n = js_http_get(url); uint8_t *p = n > 0 && (unsigned)n <= MAX_BYTES ? (uint8_t *)malloc((size_t)n) : NULL;
  *len = 0; if (p) { js_http_copy(p); *len = (size_t)n; }
  return p;
}

#elif defined(__ANDROID__)
#include <jni.h>
#include <SDL.h>
static jclass g_cls;                                      /* FindClass so enxerga as classes do app na thread do jogo */
void tcb_http_prepare(void) {
  JNIEnv *e = (JNIEnv *)SDL_AndroidGetJNIEnv(); if (!e || g_cls) return;
  jclass c = (*e)->FindClass(e, "org/libsdl/app/TcbHttp");
  if ((*e)->ExceptionCheck(e)) (*e)->ExceptionClear(e);
  if (c) { g_cls = (jclass)(*e)->NewGlobalRef(e, c); (*e)->DeleteLocalRef(e, c); }
}
uint8_t *tcb_http_get(const char *url, size_t *len) {
  JNIEnv *e = (JNIEnv *)SDL_AndroidGetJNIEnv(); Buf b = { 0 }; int ok = 0; *len = 0; if (!e || !g_cls) return NULL;
  jmethodID m = (*e)->GetStaticMethodID(e, g_cls, "get", "(Ljava/lang/String;)[B"); jstring u = (*e)->NewStringUTF(e, url);
  jbyteArray a = m && u ? (jbyteArray)(*e)->CallStaticObjectMethod(e, g_cls, m, u) : NULL;
  if ((*e)->ExceptionCheck(e)) { (*e)->ExceptionClear(e); a = NULL; }
  if (a) {
    jbyte *p = (*e)->GetByteArrayElements(e, a, NULL);
    if (p) { ok = put(&b, p, (size_t)(*e)->GetArrayLength(e, a)); (*e)->ReleaseByteArrayElements(e, a, p, JNI_ABORT); }
    (*e)->DeleteLocalRef(e, a);
  }
  if (u) (*e)->DeleteLocalRef(e, u);
  return finish(&b, ok, len);
}

#elif defined(TCB_CAM_APPLE)                               /* macOS e iOS */
uint8_t *tcb_http_apple(const char *url, size_t *len);
void tcb_http_prepare(void) {}
uint8_t *tcb_http_get(const char *url, size_t *len) { *len = 0; return tcb_http_apple(url, len); }

#elif defined(__linux__) && defined(AP_SDL)
#include <SDL.h>
static void *(*c_init)(void); static int (*c_set)(void *, int, ...); static int (*c_run)(void *); static void (*c_end)(void *);
void tcb_http_prepare(void) {
  static const char *const N[] = { "libcurl.so.4", "libcurl-gnutls.so.4", "libcurl.so" }; void *l = NULL; int (*glob)(long);
  for (int i = 0; i < 3 && !l && !c_init; i++) l = SDL_LoadObject(N[i]);
  if (!l) return;
  c_set = (int (*)(void *, int, ...))SDL_LoadFunction(l, "curl_easy_setopt"); c_run = (int (*)(void *))SDL_LoadFunction(l, "curl_easy_perform");
  c_end = (void (*)(void *))SDL_LoadFunction(l, "curl_easy_cleanup"); glob = (int (*)(long))SDL_LoadFunction(l, "curl_global_init");
  if (c_set && c_run && c_end && glob && glob(3) == 0) c_init = (void *(*)(void))SDL_LoadFunction(l, "curl_easy_init");
}
static size_t on_data(char *p, size_t a, size_t n, void *u) { return put((Buf *)u, p, a * n) ? a * n : 0; }
uint8_t *tcb_http_get(const char *url, size_t *len) {
  Buf b = { 0 }; void *c = c_init ? c_init() : NULL; *len = 0; if (!c) return NULL;
  c_set(c, 10002, url); c_set(c, 20011, on_data); c_set(c, 10001, &b);             /* URL, WRITEFUNCTION, WRITEDATA */
  c_set(c, 52, 1L); c_set(c, 45, 1L); c_set(c, 99, 1L); c_set(c, 78, 8L); c_set(c, 19, 100L); c_set(c, 20, 15L);   /* FOLLOWLOCATION, FAILONERROR, NOSIGNAL, prazo de conexao, 15 s parado = desiste */
  int ok = c_run(c) == 0; c_end(c); return finish(&b, ok, len);
}

#else                                                      /* consoles: sem HTTPS moderno; usam a imagem de cache */
void tcb_http_prepare(void) {}
uint8_t *tcb_http_get(const char *url, size_t *len) { (void)url; *len = 0; return NULL; }
#endif

static uint8_t *read_file(const char *path, size_t *len) {
  FILE *f = fopen(path, "rb"); Buf b = { 0 }; char t[1024]; size_t n; int ok = 1; *len = 0; if (!f) return NULL;
  while (ok && (n = fread(t, 1, sizeof t, f)) > 0) ok = put(&b, t, n);
  fclose(f); return finish(&b, ok, len);
}

/* ---------- download para arquivo ---------- */
#ifdef HAS_DL
enum { RUNNING, READY, DROPPED };
int tcb_http_available(void) { return 1; }
TcbDl *tcb_dl_new(const char *url, const char *path) {
  TcbDl *d = (TcbDl *)calloc(1, sizeof *d); if (!d) return NULL;
  if (strlen(url) < sizeof d->url && strlen(path) < sizeof d->path) { strcpy(d->url, url); strcpy(d->path, path); }
  tcb_http_prepare(); return d;
}
void tcb_dl_run(void *dl) {
  TcbDl *d = (TcbDl *)dl;
  if (d->url[0]) d->p = strncmp(d->url, "http", 4) ? read_file(d->url, &d->n) : tcb_http_get(d->url, &d->n);
  if (__atomic_exchange_n(&d->st, READY, __ATOMIC_ACQ_REL) == DROPPED) { free(d->p); free(d); }
}
int tcb_dl_poll(TcbDl **dl) {
  TcbDl *d = *dl; int ok = 0; FILE *f; if (!d) return 2;
  if (__atomic_load_n(&d->st, __ATOMIC_ACQUIRE) == RUNNING) return 0;
  if (d->p && (f = fopen(d->path, "wb"))) { ok = fwrite(d->p, 1, d->n, f) == d->n; if (fclose(f) != 0) ok = 0; }
  free(d->p); free(d); *dl = NULL; return ok ? 1 : -1;
}
void tcb_dl_drop(TcbDl **dl) {
  TcbDl *d = *dl; *dl = NULL;
  if (d && __atomic_exchange_n(&d->st, DROPPED, __ATOMIC_ACQ_REL) == READY) { free(d->p); free(d); }
}
#else
int tcb_http_available(void) { return 0; }
TcbDl *tcb_dl_new(const char *url, const char *path) { (void)url; (void)path; return NULL; }
void tcb_dl_run(void *dl) { (void)dl; }
int tcb_dl_poll(TcbDl **dl) { (void)dl; return 2; }
void tcb_dl_drop(TcbDl **dl) { (void)dl; }
#endif

/* ---------- banner ---------- */
/* Primeira linha que nao e vazia nem comentario (# ou ;), como NewsData.readFirstValue. Consome p. */
static int first_value(uint8_t *p, size_t n, char *out, size_t cap) {
  size_t i = n >= 3 && p && !memcmp(p, "\xEF\xBB\xBF", 3) ? 3 : 0; int ok = 0;
  while (p && i < n && !ok) {
    size_t a = i, e; while (i < n && p[i] != 10) i++;
    e = i++; while (a < e && p[a] <= 32) a++;
    while (e > a && p[e - 1] <= 32) e--;
    if (e > a && p[a] != '#' && p[a] != ';' && e - a < cap) { memcpy(out, p + a, e - a); out[e - a] = 0; ok = 1; }
  }
  free(p); return ok;
}
void tcb_news_run(void *news) {
  TcbNews *w = (TcbNews *)news; char url[1024]; size_t n; uint8_t *p = read_file(w->ini, &n);
  if (first_value(p, n, url, sizeof url)) {                /* news.ini vazio = sem banner */
    p = tcb_http_get(url, &n);
    if (first_value(p, n, url, sizeof url)) w->px = tcb_http_get(url, &w->len);
    if (w->px) { FILE *f = fopen(w->cache, "wb"); if (f) { fwrite(w->px, 1, w->len, f); fclose(f); } }
    else w->px = read_file(w->cache, &w->len);             /* sem internet: o ultimo banner baixado (ou copiado a mao) */
  }
  w->done = 1;
}
