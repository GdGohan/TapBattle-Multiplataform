/* j2c_runtime.h — runtime do tradutor j2c v4 (Java -> C) para o port do TCB.
 *
 * Contem o que a linguagem Java da de graca e o C nao:
 *   - arrays com comprimento (cabecalho escondido antes do primeiro elemento)
 *   - String imutavel (const char * + helpers Str_*)
 *   - colecoes genericas (J2CList / J2CMap / J2CSet / J2CIter) com valores como void*
 *   - boxing de primitivos (Integer/Long/Float/Double/Boolean/Character)
 *   - concatenacao de String com qualquer tipo (anel de buffers)
 *   - tags de classe para instanceof
 *
 * Limitacoes conhecidas (documentadas em DOCUMENTATION/PORT_C.md):
 *   - sem coletor de lixo: objetos alocados com new nao sao liberados automaticamente
 *   - J2C_CONCAT usa um anel de 16 buffers: copie o resultado se for guardar
 */
#ifndef J2C_RUNTIME_H
#define J2C_RUNTIME_H
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <math.h>
#include "j2c_memory.h"
#ifndef J2C_OBJECT_CALLOC
#define J2C_OBJECT_CALLOC(n, size) J2C_mem_calloc((n), (size))
#endif

/* ---------- TODO / revisao ---------- */
/* J2C_TODO: trecho que o tradutor nao converteu. E um lvalue global (para que
 * atribuicoes como `J2C_TODO(...) = x` compilam) e vale 0 em leitura. */
static int64_t j2c_todo_sink;
#ifndef J2C_TODO
#define J2C_TODO(...) (j2c_todo_sink)
#endif
#define J2C_REVIEW_NOTE 1

/* ---------- arrays ---------- */
typedef struct J2CArrHdr { size_t len; size_t pad; } J2CArrHdr;

static inline void *J2C_arrnew(size_t elem, size_t n) {
    size_t count = n ? n : 1;
    if (elem && count > (SIZE_MAX - sizeof(J2CArrHdr)) / elem) { extern void ap_oom_report(size_t); ap_oom_report(SIZE_MAX); return NULL; }
    size_t bytes = sizeof(J2CArrHdr) + count * elem;
    J2CArrHdr *h = (J2CArrHdr *)J2C_mem_calloc(1, bytes);
    if (!h) { extern void ap_oom_report(size_t); ap_oom_report(bytes); return NULL; }
    h->len = n;
    return (void *)(h + 1);
}
#define J2C_NEWARR(T, N) ((T *)J2C_arrnew(sizeof(T), (size_t)(N)))
static inline void J2C_arrfree(void *p) { if (p) J2C_mem_free((J2CArrHdr *)p - 1); }     /* libera array de J2C_arrnew (Java usava GC) */
#define J2C_ALEN(p) ((p) ? ((J2CArrHdr *)(p))[-1].len : 0)
/* Arrays.copyOf(src, n) e Arrays.copyOfRange(src, from, to) (arrays = ponteiro + cabecalho de tamanho). */
static inline void *J2C_arrcopyOf(const void *src, int32_t n, size_t esz) {
    if (n < 0) n = 0;
    int32_t old = (int32_t)J2C_ALEN(src);
    void *dst = J2C_arrnew(esz, (size_t)n);
    int32_t m = old < n ? old : n;
    if (m > 0 && dst) memcpy(dst, src, (size_t)m * esz);
    return dst;
}
/* Arrays.equals para arrays de primitivos: mesmo tamanho e mesmos bytes (null so e igual a null). */
static inline bool J2C_arrEquals(const void *a, const void *b, size_t elem) {
    if (a == b) return true;
    if (!a || !b) return false;
    if (J2C_ALEN(a) != J2C_ALEN(b)) return false;
    return memcmp(a, b, (size_t)J2C_ALEN(a) * elem) == 0;
}
static inline void *J2C_arrcopyRange(const void *src, int32_t from, int32_t to, size_t esz) {
    int32_t n = to - from; if (n < 0) n = 0;
    void *dst = J2C_arrnew(esz, (size_t)n);
    int32_t old = (int32_t)J2C_ALEN(src);
    for (int32_t i = 0; i < n && from + i < old; i++) memcpy((char *)dst + (size_t)i * esz, (const char *)src + (size_t)(from + i) * esz, esz);
    return dst;
}
/* array literal: J2C_ARRLIT(int32_t, 3, 1, 2, 3) */
static inline void *J2C_arrlit(size_t elem, size_t n, const void *src) {
    void *p = J2C_arrnew(elem, n);
    if (p && src) memcpy(p, src, n * elem);
    return p;
}
#define J2C_ARRLIT(T, N, ...) ((T *)J2C_arrlit(sizeof(T), (N), (T[]){__VA_ARGS__}))
#define J2C_ARRLIT0(T) ((T *)J2C_arrnew(sizeof(T), 0))

/* array de arrays: new T[a][b] */
static inline void *J2C_arrnew2(size_t elem, size_t a, size_t b) {
    void **p = (void **)J2C_arrnew(sizeof(void *), a);
    if (!p) return NULL;
    for (size_t i = 0; i < a; i++) p[i] = J2C_arrnew(elem, b);
    return p;
}
#define J2C_NEWARR2(T, A, B) ((T **)J2C_arrnew2(sizeof(T), (size_t)(A), (size_t)(B)))

/* ---------- String ---------- */
/* Strings temporarias (concatenacao, valueOf, substring...): arena por quadro na thread principal,
 * liberada por J2C_str_frame_end() no fim de cada quadro; nas outras threads, heap. Antes era um anel
 * de 16 buffers de 512 bytes POR ARQUIVO .c (~2 MB no total), que cortava textos longos e era
 * sobrescrito depois de 16 concatenacoes (caminhos acumulados em Utility.copyAsset, campos com lixo).
 * Quem GUARDA a string (campo, static, array, colecao) recebe J2C_strkeep(s) do tradutor. */
char *J2C_stralloc(size_t n);                 /* n bytes (com o \0), conteudo indefinido */
const char *J2C_strkeep(const char *s);       /* copia para o heap se s estiver na arena; senao devolve s */
bool J2C_str_in_arena(const void *p);
void J2C_str_frame_end(void);                 /* laco principal, depois de desenhar o quadro */
void J2C_str_set_main_thread(void);           /* chamar uma vez na thread do laco principal */
#define J2C_STR_CAP 512                       /* tamanho de J2C_strslot() (para snprintf de numeros/datas) */
static inline char *J2C_strslot(void) { char *d = J2C_stralloc(J2C_STR_CAP); d[0] = 0; return d; }
static inline const char *J2C_concat(const char *a, const char *b) {
    if (!a) a = "null";
    if (!b) b = "null";
    size_t la = strlen(a), lb = strlen(b);
    char *d = J2C_stralloc(la + lb + 1);
    memcpy(d, a, la); memcpy(d + la, b, lb); d[la + lb] = 0;
    return d;
}
#define J2C_CONCAT(a, b) J2C_concat((a), (b))
#define J2C_CONCAT_I(a, b) J2C_concat((a), Str_valueOfI((int32_t)(b)))

static inline const char *Str_valueOfI(int32_t v) { char *d = J2C_stralloc(24); snprintf(d, 24, "%ld", (long)v); return d; }
static inline const char *Str_valueOfL(int64_t v) { char *d = J2C_stralloc(24); snprintf(d, 24, "%lld", (long long)v); return d; }
static inline const char *Str_valueOfF(float v)   { char *d = J2C_stralloc(32); snprintf(d, 32, "%g", (double)v); return d; }
static inline const char *Str_valueOfD(double v)  { char *d = J2C_stralloc(32); snprintf(d, 32, "%g", v); return d; }
static inline const char *Str_valueOfB(bool v)    { return v ? "true" : "false"; }
static inline const char *Str_valueOfC(int c)     { char *d = J2C_stralloc(2); snprintf(d, 2, "%c", (char)c); return d; }
static inline const char *Str_valueOfO(const void *o) { return o ? "obj" : "null"; }

static inline int32_t Str_len(const char *s) { return s ? (int32_t)strlen(s) : 0; }
/* String.toCharArray(): chars (bytes ASCII/UTF-8 dos dados do jogo) em array uint16 com cabecalho. */
static inline uint16_t *Str_toCharArray(const char *s) {
    int32_t n = Str_len(s);
    uint16_t *a = J2C_NEWARR(uint16_t, n);
    for (int32_t i = 0; i < n; i++) a[i] = (uint16_t)(unsigned char)s[i];
    return a;
}
static inline uint16_t Str_charAt(const char *s, int32_t i) {
    if (!s || i < 0 || i >= (int32_t)strlen(s)) return 0;
    return (uint16_t)(unsigned char)s[i];
}
static inline const char *Str_sub2(const char *s, int32_t a, int32_t b);
static inline const char *Str_sub(const char *s, int32_t a) { return Str_sub2(s, a, Str_len(s)); }
static inline const char *Str_sub2(const char *s, int32_t a, int32_t b) {
    if (!s) return "";
    int32_t n = Str_len(s);
    if (a < 0) a = 0; if (b > n) b = n; if (b < a) b = a;
    int32_t k = b - a;
    char *d = J2C_stralloc((size_t)k + 1);
    memcpy(d, s + a, (size_t)k); d[k] = 0;
    return d;
}
static inline bool Str_eq(const char *a, const char *b) {
    if (a == b) return true;
    if (!a || !b) return false;
    return strcmp(a, b) == 0;
}
static inline bool Str_eqIC(const char *a, const char *b) {
    if (!a || !b) return a == b;
    while (*a && *b) { int ca = *a, cb = *b; if (ca >= 'A' && ca <= 'Z') ca += 32; if (cb >= 'A' && cb <= 'Z') cb += 32; if (ca != cb) return false; a++; b++; }
    return *a == *b;
}
static inline int32_t Str_indexOf(const char *s, const char *sub) {
    if (!s || !sub) return -1;
    const char *p = strstr(s, sub);
    return p ? (int32_t)(p - s) : -1;
}
static inline int32_t Str_indexOfC(const char *s, int c) {
    if (!s) return -1;
    const char *p = strchr(s, c);
    return p ? (int32_t)(p - s) : -1;
}
static inline int32_t Str_indexOfFrom(const char *s, const char *sub, int32_t from) {
    if (!s || !sub || from < 0) return -1;
    if (from > Str_len(s)) return -1;
    const char *p = strstr(s + from, sub);
    return p ? (int32_t)(p - s) : -1;
}
static inline int32_t Str_indexOfCharFrom(const char *s, int ch, int32_t from) {
    if (!s || from < 0) return -1;
    int32_t n = Str_len(s);
    if (from > n) return -1;
    const char *p = strchr(s + from, ch);
    return p ? (int32_t)(p - s) : -1;
}
static inline int32_t Str_lastIndexOf(const char *s, const char *sub) {
    if (!s || !sub) return -1;
    int32_t n = Str_len(s), m = Str_len(sub), best = -1;
    for (int32_t i = 0; i + m <= n; i++) if (!strncmp(s + i, sub, (size_t)m)) best = i;
    return best;
}
static inline int32_t Str_lastIndexOfFrom(const char *s, const char *sub, int32_t from) {
    if (!s || !sub || from < 0) return -1;
    int32_t n = Str_len(s), m = Str_len(sub);
    if (m > n) return -1;
    if (from > n - m) from = n - m;
    for (int32_t i = from; i >= 0; i--) if (!strncmp(s + i, sub, (size_t)m)) return i;
    return -1;
}
static inline int32_t Str_lastIndexOfCharFrom(const char *s, int ch, int32_t from) {
    if (!s) return -1;
    int32_t n = Str_len(s); if (from >= n) from = n - 1;
    for (int32_t i = from; i >= 0; i--) if ((unsigned char)s[i] == (unsigned char)ch) return i;
    return -1;
}
static inline bool Str_startsWith(const char *s, const char *p) {
    if (!s || !p) return false;
    return strncmp(s, p, strlen(p)) == 0;
}
static inline bool Str_endsWith(const char *s, const char *p) {
    if (!s || !p) return false;
    size_t n = strlen(s), m = strlen(p);
    return m <= n && !strcmp(s + n - m, p);
}
static inline bool Str_contains(const char *s, const char *p) { return Str_indexOf(s, p) >= 0; }
static inline bool Str_isEmpty(const char *s) { return !s || !*s; }
/* ordenacao estavel e String.format (j2c_sort.c) */
typedef int32_t (*J2CCmpFn)(void *self, void *a, void *b);
void J2C_sortPtrs(void **v, int32_t n, J2CCmpFn f, void *obj, int kind);
void J2C_sortPrim(void *arr, int kind);
const char *Str_format(const char *fmt, ...);
static inline const char *Str_valueOfObj(const void *p) { return p ? (const char *)p : "null"; }
/* Math.min/max/abs inteiros (j2c.py: math_call_typed). abs(INT_MIN) == INT_MIN como no Java, sem estouro com sinal. */
static inline int32_t J2C_minI(int32_t a, int32_t b) { return a < b ? a : b; }
static inline int32_t J2C_maxI(int32_t a, int32_t b) { return a > b ? a : b; }
static inline int32_t J2C_absI(int32_t a) { return a < 0 ? (int32_t)(0u - (uint32_t)a) : a; }
static inline int64_t J2C_minL(int64_t a, int64_t b) { return a < b ? a : b; }
static inline int64_t J2C_maxL(int64_t a, int64_t b) { return a > b ? a : b; }
static inline int64_t J2C_absL(int64_t a) { return a < 0 ? (int64_t)(0ull - (uint64_t)a) : a; }
/* regex (j2c_regex.c): motor com grupos numerados como no Java; padroes compilados ficam em cache */
#define J2C_RX_MAXG 32
typedef struct J2CRx J2CRx;
J2CRx *j2c_rx_compile(const char *src, int32_t flags);   /* flags do java.util.regex.Pattern: 2 = CASE_INSENSITIVE, 32 = DOTALL */
bool j2c_rx_ok(const J2CRx *rx);
int32_t j2c_rx_groups(const J2CRx *rx);
bool j2c_rx_exec(const J2CRx *rx, const char *text, int32_t len, int32_t from, bool full, bool anchored, int32_t *s, int32_t *e);
const char *j2c_rx_replace(const J2CRx *rx, const char *s, const char *rep, bool all);
const char **Str_splitLimit(const char *s, const char *sep, int32_t limit);
bool Str_matches(const char *s, const char *re);
const char *Str_replaceAll(const char *s, const char *re, const char *rep);
const char *Str_replaceFirst(const char *s, const char *re, const char *rep);
static inline int J2C_cmpStrIC(const char *a, const char *b) {
    if (!a) a = ""; if (!b) b = "";
    for (;; a++, b++) { int x = tolower((unsigned char)*a), y = tolower((unsigned char)*b); if (x != y) return x - y; if (!*a) return 0; }
}
/* java.lang.Character / Integer / Float / Double estaticos */
static inline bool J2C_isWhitespace(int c) { return c == ' ' || (c >= 9 && c <= 13) || (c >= 28 && c <= 31); }
static inline bool J2C_isDigit(int c) { return c >= '0' && c <= '9'; }
static inline bool J2C_isLetter(int c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c >= 0xC0; }
static inline bool J2C_isLetterOrDigit(int c) { return J2C_isLetter(c) || J2C_isDigit(c); }
static inline bool J2C_isUpperCase(int c) { return c >= 'A' && c <= 'Z'; }
static inline bool J2C_isLowerCase(int c) { return c >= 'a' && c <= 'z'; }
static inline int J2C_charLower(int c) { return (c >= 'A' && c <= 'Z') ? c + 32 : c; }
static inline int J2C_charUpper(int c) { return (c >= 'a' && c <= 'z') ? c - 32 : c; }
static inline int J2C_charDigit(int c, int radix) {
    int v = (c >= '0' && c <= '9') ? c - '0' : (c >= 'a' && c <= 'z') ? c - 'a' + 10 : (c >= 'A' && c <= 'Z') ? c - 'A' + 10 : -1;
    return (v >= 0 && v < radix) ? v : -1;
}
static inline int J2C_charNumeric(int c) { return J2C_charDigit(c, 36); }
static inline const char *Str_hexI(int32_t v) { char *d = J2C_stralloc(12); snprintf(d, 12, "%x", (unsigned)v); return d; }
static inline int32_t J2C_nlz(int32_t v) { uint32_t u = (uint32_t)v; if (!u) return 32; int n = 0; while (!(u & 0x80000000u)) { u <<= 1; n++; } return n; }
static inline int32_t J2C_cmpI(int64_t a, int64_t b) { return a < b ? -1 : a > b ? 1 : 0; }
static inline int32_t J2C_cmpD(double a, double b) { return a < b ? -1 : a > b ? 1 : (a == b ? 0 : (a != a ? (b != b ? 0 : 1) : -1)); }
static inline bool J2C_isNaN(double v) { return v != v; }
static inline float J2C_intBitsToFloat(int32_t v) { float f; memcpy(&f, &v, 4); return f; }
static inline int32_t J2C_floatToIntBits(float f) { int32_t v; memcpy(&v, &f, 4); return v; }
static inline double J2C_longBitsToDouble(int64_t v) { double f; memcpy(&f, &v, 8); return f; }
static inline int64_t J2C_doubleToLongBits(double f) { int64_t v; memcpy(&v, &f, 8); return v; }
static inline const char *Str_toUpper(const char *s) {
    if (!s) return "";
    size_t n = strlen(s); char *d = J2C_stralloc(n + 1);
    for (size_t i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 'a' && c <= 'z') c -= 32;
        else if (i && (unsigned char)s[i - 1] == 0xC3 && c >= 0xA0 && c <= 0xBE && c != 0xB7) c -= 32;   /* acentos em UTF-8 */
        d[i] = (char)c;
    }
    d[n] = 0; return d;
}
static inline const char *Str_toLower(const char *s) {
    if (!s) return "";
    size_t n = strlen(s); char *d = J2C_stralloc(n + 1);
    for (size_t i = 0; i < n; i++) d[i] = (char)((s[i] >= 'A' && s[i] <= 'Z') ? s[i] + 32 : s[i]);
    d[n] = 0; return d;
}
static inline const char *Str_trim(const char *s) {
    if (!s) return "";
    while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r') s++;
    size_t n = strlen(s); char *d = J2C_stralloc(n + 1);
    memcpy(d, s, n); d[n] = 0;
    while (n && (d[n - 1] == ' ' || d[n - 1] == '\t' || d[n - 1] == '\n' || d[n - 1] == '\r')) d[--n] = 0;
    return d;
}
static inline const char *Str_replace(const char *s, const char *a, const char *b) {
    if (!s || !a || !*a) return s ? s : "";
    size_t la = strlen(a), lb = b ? strlen(b) : 0, hits = 0;
    for (const char *q = strstr(s, a); q; q = strstr(q + la, a)) hits++;
    size_t cap = strlen(s) + hits * lb, o = 0;      /* tamanho exato (antes: cortava em 511) */
    char *d = J2C_stralloc(cap + 1);
    for (const char *p = s; *p && o < cap;) {
        if (!strncmp(p, a, la)) { for (size_t i = 0; i < lb && o < cap; i++) d[o++] = b[i]; p += la; }
        else d[o++] = *p++;
    }
    d[o] = 0; return d;
}
static inline const char *Str_replaceC(const char *s, int a, int b) {
    char sa[2] = {(char)a, 0}, sb[2] = {(char)b, 0};
    return Str_replace(s, sa, sb);
}
static inline int32_t Str_hashCode(const char *s) {
    int32_t h = 0; if (!s) return 0;
    for (const char *p = s; *p; p++) h = h * 31 + (int32_t)(unsigned char)*p;
    return h;
}
static inline int32_t Str_compareTo(const char *a, const char *b) {
    if (!a) return b ? -1 : 0; if (!b) return 1;
    return strcmp(a, b);
}
/* split: String.split(regex[, limit]) do Java (regex; separador simples vai pelo caminho literal) */
static inline const char **Str_split(const char *s, const char *sep) { return Str_splitLimit(s, sep, 0); }
static inline const char **Str_splitMax(const char *s, const char *sep, int32_t max) { return Str_splitLimit(s, sep, max); }
static inline const char *Str_fromChars(const uint16_t *cs, int32_t n) {
    if (n < 0) n = 0;
    char *d = J2C_stralloc((size_t)n + 1);
    for (int32_t i = 0; i < n; i++) d[i] = (char)(cs[i] & 0xFF);
    d[n] = 0; return d;
}
static inline int8_t *Str_getBytes(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s);
    int8_t *bytes = J2C_NEWARR(int8_t, n);
    if (bytes && n) memcpy(bytes, s, n);
    return bytes;
}
static inline const char *Str_dup(const char *s) { return s ? J2C_mem_strdup(s) : NULL; }
/* new String(byte[] [, charset]) / new String(byte[], off, len [, charset]): os bytes ja sao UTF-8/ASCII,
 * entao a copia e direta. Aloca com malloc (a string sobrevive; o anel J2C_strslot seria sobrescrito). */
static inline const char *Str_fromBytesRange(const int8_t *b, int32_t off, int32_t n) {
    int32_t len = (int32_t)J2C_ALEN(b);
    if (!b || off < 0 || off > len) return "";
    if (n < 0) n = 0; if (n > len - off) n = len - off;
    /* String temporaria como as demais (J2C_stralloc: arena do quadro na thread principal; quem guarda em campo ou
     * colecao recebe J2C_strkeep do tradutor). Antes era J2C_mem_malloc permanente: cada new String(byte[]) vazava
     * (ex.: os ids de chunk "RIFF"/"fmt " em SoundEffect.parseWav, a cada som carregado). */
    char *d = J2C_stralloc((size_t)n + 1);
    memcpy(d, b + off, (size_t)n); d[n] = 0;
    return d;
}
static inline const char *Str_fromBytes(const int8_t *b) { return Str_fromBytesRange(b, 0, (int32_t)J2C_ALEN(b)); }
/* Shift_JIS (implementado em j2c_sjis.c) */
const char *J2C_sjisToUtf8(const int8_t *src, int32_t off, int32_t n);
bool J2C_isUtf8(const int8_t *src, int32_t n);
const char *J2C_strFromBytesCS(const int8_t *b, int32_t off, int32_t n, const char *cs);
const char *J2C_decodeUtf8OrSjis(const int8_t *b);
int8_t *J2C_sjisFromUtf8(const char *s);          /* String.getBytes("Shift_JIS") */
const char *J2C_sjisDecodeStrict(const int8_t *b);   /* decoder com REPORT: NULL se invalido */
/* new String(char[]) / new String(char[], off, n) */
static inline const char *Str_fromCharArr(const uint16_t *cs, int32_t off, int32_t n) {
    int32_t len = (int32_t)J2C_ALEN(cs);
    if (!cs || off < 0 || off > len) return "";
    if (n < 0) n = 0; if (n > len - off) n = len - off;
    char *d = J2C_stralloc((size_t)n + 1);             /* temporaria (ver Str_fromBytesRange) */
    for (int32_t i = 0; i < n; i++) d[i] = (char)(cs[off + i] & 0xFF);
    d[n] = 0; return d;
}

/* ---------- boxing ---------- */
static inline void *J2C_box(int32_t v) { int32_t *p = (int32_t *)J2C_mem_malloc(sizeof(int32_t)); if (p) *p = v; return p; }
static inline int32_t J2C_unbox_i(const void *p) { return p ? *(const int32_t *)p : 0; }
static inline void *J2C_boxl(int64_t v) { int64_t *p = (int64_t *)J2C_mem_malloc(sizeof(int64_t)); if (p) *p = v; return p; }
static inline int64_t J2C_unbox_l(const void *p) { return p ? *(const int64_t *)p : 0; }
static inline void *J2C_boxf(float v) { float *p = (float *)J2C_mem_malloc(sizeof(float)); if (p) *p = v; return p; }
static inline float J2C_unbox_f(const void *p) { return p ? *(const float *)p : 0; }
static inline void *J2C_boxd(double v) { double *p = (double *)J2C_mem_malloc(sizeof(double)); if (p) *p = v; return p; }
static inline double J2C_unbox_d(const void *p) { return p ? *(const double *)p : 0; }
static inline void *J2C_boxb(bool v) { bool *p = (bool *)J2C_mem_malloc(sizeof(bool)); if (p) *p = v; return p; }
/* Integer "cru": trechos traduzidos (hdatGD, Builder/CompileError...) guardam o valor direto no ponteiro (return value; num metodo Integer).
 * Nenhum ponteiro valido cai em [-65536, 65535], entao esse intervalo e lido como o proprio inteiro; o resto e uma caixa de verdade. */
static inline int32_t J2C_unboxi(const void *p) { intptr_t v = (intptr_t)p; if (v >= -65536 && v < 65536) return (int32_t)v; return *(const int32_t *)p; }
static inline int64_t J2C_unboxl(const void *p) { return p ? *(const int64_t *)p : 0; }
static inline float J2C_unboxf(const void *p) { return p ? *(const float *)p : 0.0f; }
static inline double J2C_unboxd(const void *p) { return p ? *(const double *)p : 0.0; }
static inline bool J2C_unboxb(const void *p) { return p ? *(const bool *)p : false; }
static inline bool J2C_unbox_b(const void *p) { return p ? *(const bool *)p : false; }

/* ---------- listas ---------- */
typedef struct J2CList { int32_t n, cap; void **v; } J2CList;
static inline J2CList *J2CList_new(void) { return (J2CList *)J2C_mem_calloc(1, sizeof(J2CList)); }
static inline J2CList *J2CList_newCap(int32_t cap) { J2CList *l = J2CList_new(); if (!l) return NULL; if (cap < 0) cap = 0; l->cap = cap; if (cap) { l->v = (void **)J2C_mem_calloc((size_t)cap, sizeof(void *)); if (!l->v) { J2C_mem_free(l); return NULL; } } return l; }
static inline bool J2CList_add(J2CList *l, void *x) {
    if (!l) return false;
    if (l->n == l->cap) { int32_t nc = l->cap ? l->cap * 2 : 4; if (nc < l->cap || (size_t)nc > SIZE_MAX / sizeof(void *)) return false; void **nv = (void **)J2C_mem_realloc(l->v, (size_t)nc * sizeof(void *)); if (!nv) return false; l->v = nv; l->cap = nc; }
    l->v[l->n++] = x;
    return true;
}
static inline void *J2CList_get(const J2CList *l, int32_t i) { return (l && i >= 0 && i < l->n) ? l->v[i] : NULL; }
static inline void J2CList_set(J2CList *l, int32_t i, void *x) { if (l && i >= 0 && i < l->n) l->v[i] = x; }
static inline int32_t J2CList_size(const J2CList *l) { return l ? l->n : 0; }
static inline void J2CList_clear(J2CList *l) { if (l) l->n = 0; }
static inline void *J2CList_removeAt(J2CList *l, int32_t i) {
    if (!l || i < 0 || i >= l->n) return NULL;
    void *x = l->v[i];
    memmove(l->v + i, l->v + i + 1, (size_t)(l->n - i - 1) * sizeof(void *));
    l->n--; return x;
}
/* Igualdade de elementos/chaves por tipo (kind), escolhida pelo tradutor a partir do tipo generico:
 *   0 ponteiro (objetos)   1 String (conteudo)   2 Integer/Short/Byte/Character (int32 boxed)
 *   3 Long   4 Float   5 Double   6 Boolean.   Sem isto, `list.contains(Integer.valueOf(3))` e
 *   `map.get("A")` comparavam ponteiros e nunca achavam o elemento. */
#define J2C_K_PTR 0
#define J2C_K_STR 1
#define J2C_K_INT 2
#define J2C_K_LONG 3
#define J2C_K_FLOAT 4
#define J2C_K_DOUBLE 5
#define J2C_K_BOOL 6
static inline bool J2C_eqk(const void *a, const void *b, int kind) {
    if (a == b) return true;
    if (!a || !b) return false;
    switch (kind) {
    case J2C_K_STR: return strcmp((const char *)a, (const char *)b) == 0;
    case J2C_K_INT: return *(const int32_t *)a == *(const int32_t *)b;
    case J2C_K_LONG: return *(const int64_t *)a == *(const int64_t *)b;
    case J2C_K_FLOAT: return *(const float *)a == *(const float *)b;
    case J2C_K_DOUBLE: return *(const double *)a == *(const double *)b;
    case J2C_K_BOOL: return *(const bool *)a == *(const bool *)b;
    default: return false;
    }
}
static inline uint32_t J2C_hashk(const void *k, int kind) {
    uint32_t h = 2166136261u;
    switch (kind) {
    case J2C_K_STR: if (!k) return 0; for (const unsigned char *s = (const unsigned char *)k; *s; s++) h = (h ^ *s) * 16777619u; return h;
    case J2C_K_INT: if (!k) return 0; return (uint32_t)(*(const int32_t *)k) * 2654435761u;
    case J2C_K_LONG: { if (!k) return 0; int64_t v = *(const int64_t *)k; return (uint32_t)(v ^ (v >> 32)) * 2654435761u; }
    case J2C_K_FLOAT: { if (!k) return 0; uint32_t bits; memcpy(&bits, k, 4); return bits * 2654435761u; }
    case J2C_K_DOUBLE: { if (!k) return 0; uint64_t bits; memcpy(&bits, k, 8); return (uint32_t)(bits ^ (bits >> 32)) * 2654435761u; }
    case J2C_K_BOOL: return (k && *(const bool *)k) ? 1u : 0u;
    default: { uintptr_t pp = (uintptr_t)k; return (uint32_t)(pp ^ (pp >> 13)) * 2654435761u; }
    }
}
static inline int32_t J2CList_indexOfK(const J2CList *l, const void *x, int kind) {
    if (!l) return -1;
    for (int32_t i = 0; i < l->n; i++) if (J2C_eqk(l->v[i], x, kind)) return i;
    return -1;
}
static inline bool J2CList_containsK(const J2CList *l, const void *x, int kind) { return J2CList_indexOfK(l, x, kind) >= 0; }
static inline bool J2CList_removeObjK(J2CList *l, const void *x, int kind) {
    int32_t i = J2CList_indexOfK(l, x, kind);
    if (i < 0) return false;
    J2CList_removeAt(l, i); return true;
}
/* Set.add: so insere se ainda nao existe (HashSet/LinkedHashSet sao J2CList); devolve true se inseriu */
static inline bool J2CList_addUniqueK(J2CList *l, void *x, int kind) {
    if (!l || J2CList_indexOfK(l, x, kind) >= 0) return false;
    J2CList_add(l, x); return true;
}
static inline bool J2CList_removeObj(J2CList *l, void *x) { return J2CList_removeObjK(l, x, 0); }
static inline int32_t J2CList_indexOf(const J2CList *l, void *x) { return J2CList_indexOfK(l, x, 0); }
static inline bool J2CList_contains(const J2CList *l, void *x) { return J2CList_indexOfK(l, x, 0) >= 0; }
void J2CList_sortCmp(J2CList *l, J2CCmpFn f, void *obj, int kind);   /* j2c_sort.c */
/* ArrayDeque/Queue/Stack sobre J2CList */
static inline void *J2CList_peekFirst(const J2CList *l) { return (l && l->n > 0) ? l->v[0] : NULL; }
static inline void *J2CList_peekLast(const J2CList *l) { return (l && l->n > 0) ? l->v[l->n - 1] : NULL; }
static inline void *J2CList_pollFirst(J2CList *l) { if (!l || l->n <= 0) return NULL; return J2CList_removeAt(l, 0); }
static inline void *J2CList_pollLast(J2CList *l) { if (!l || l->n <= 0) return NULL; return J2CList_removeAt(l, l->n - 1); }
static inline void J2CList_addAll(J2CList *l, const J2CList *o) { if (o) for (int32_t i = 0; i < o->n; i++) J2CList_add(l, o->v[i]); }
static inline void J2CList_addAt(J2CList *l, int32_t i, void *x) {
    if (!l) return;
    J2CList_add(l, NULL);
    if (i < 0) i = 0; if (i > l->n - 1) i = l->n - 1;
    memmove(l->v + i + 1, l->v + i, (size_t)(l->n - 1 - i) * sizeof(void *));
    l->v[i] = x;
}

/* List.toArray(new T[n]): copia os ponteiros para um array Java (com cabecalho de tamanho). */
static inline void *J2CList_toArray(const J2CList *l) {
    int32_t n = l ? l->n : 0;
    void **a = (void **)J2C_arrnew(sizeof(void *), (size_t)n);
    if (a && n > 0) memcpy(a, l->v, (size_t)n * sizeof(void *));
    return a;
}

/* ---------- mapas (hash por chave: string/int/ponteiro) ---------- */
typedef struct J2CMapEntry { const void *k; void *v; uint32_t h; bool used; } J2CMapEntry;
typedef struct J2CMap { int32_t n, cap; J2CMapEntry *e; int32_t kind; } J2CMap;   /* kind: J2C_K_* (igualdade das chaves) */
static inline J2CMap *J2CMap_new(void) { J2CMap *m = (J2CMap *)J2C_mem_calloc(1, sizeof(J2CMap)); if (!m) return NULL; m->cap = 8; m->e = (J2CMapEntry *)J2C_mem_calloc((size_t)m->cap, sizeof(J2CMapEntry)); if (!m->e) { J2C_mem_free(m); return NULL; } return m; }
static inline bool J2CMap_grow(J2CMap *m) {
    if (!m || m->cap > INT32_MAX / 2) return false;
    int32_t oc = m->cap, nc = oc * 2; J2CMapEntry *oe = m->e;
    J2CMapEntry *ne = (J2CMapEntry *)J2C_mem_calloc((size_t)nc, sizeof(J2CMapEntry));
    if (!ne) return false;
    for (int32_t i = 0; i < oc; i++) if (oe[i].used) {
        uint32_t j = oe[i].h & (uint32_t)(nc - 1);
        while (ne[j].used) j = (j + 1) & (uint32_t)(nc - 1);
        ne[j] = oe[i];
    }
    m->e = ne; m->cap = nc; J2C_mem_free(oe); return true;
}
/* Map.put: devolve o valor anterior (NULL se a chave era nova), como no Java. */
static inline void *J2CMap_put(J2CMap *m, const void *k, void *v) {
    if (!m || !m->e) return NULL;
    if ((m->n + 1) * 4 >= m->cap * 3 && !J2CMap_grow(m)) return NULL;
    uint32_t h = J2C_hashk(k, m->kind), j = h & (uint32_t)(m->cap - 1);
    while (m->e[j].used && !J2C_eqk(m->e[j].k, k, m->kind)) j = (j + 1) & (uint32_t)(m->cap - 1);
    void *old = NULL;
    if (!m->e[j].used) { m->e[j].used = true; m->e[j].k = k; m->e[j].h = h; m->n++; }
    else old = m->e[j].v;
    m->e[j].v = v;
    return old;
}
/* put com o tipo da chave (o tradutor passa J2C_K_* conforme o K de Map<K,V>); fixa o tipo no primeiro put */
static inline void *J2CMap_putK(J2CMap *m, const void *k, void *v, int kind) {
    if (m && m->n == 0) m->kind = kind;
    return J2CMap_put(m, k, v);
}
static inline void *J2CMap_get(const J2CMap *m, const void *k) {
    if (!m) return NULL;
    uint32_t h = J2C_hashk(k, m->kind), j = h & (uint32_t)(m->cap - 1);
    for (int32_t i = 0; i < m->cap; i++) {
        if (!m->e[j].used) return NULL;
        if (J2C_eqk(m->e[j].k, k, m->kind)) return m->e[j].v;
        j = (j + 1) & (uint32_t)(m->cap - 1);
    }
    return NULL;
}
static inline bool J2CMap_has(const J2CMap *m, const void *k) {
    if (!m) return false;
    uint32_t h = J2C_hashk(k, m->kind), j = h & (uint32_t)(m->cap - 1);
    for (int32_t i = 0; i < m->cap; i++) {
        if (!m->e[j].used) return false;
        if (J2C_eqk(m->e[j].k, k, m->kind)) return true;
        j = (j + 1) & (uint32_t)(m->cap - 1);
    }
    return false;
}
static inline int32_t J2CMap_size(const J2CMap *m) { return m ? m->n : 0; }
static inline void J2CMap_remove(J2CMap *m, const void *k) {
    if (!m) return;
    uint32_t h = J2C_hashk(k, m->kind), j = h & (uint32_t)(m->cap - 1);
    for (int32_t i = 0; i < m->cap; i++) {
        if (!m->e[j].used) return;
        if (J2C_eqk(m->e[j].k, k, m->kind)) {
            /* remocao com realocacao do cluster: so marcar vazio quebrava a busca das chaves seguintes (sondagem linear) */
            m->e[j].used = false; m->e[j].v = NULL; m->e[j].k = NULL; m->n--;
            uint32_t q = (j + 1) & (uint32_t)(m->cap - 1);
            while (m->e[q].used) {
                J2CMapEntry t = m->e[q]; m->e[q].used = false; m->e[q].v = NULL; m->e[q].k = NULL; m->n--;
                J2CMap_put(m, t.k, t.v);
                q = (q + 1) & (uint32_t)(m->cap - 1);
            }
            return;
        }
        j = (j + 1) & (uint32_t)(m->cap - 1);
    }
}
/* chaves por indice (para keySet/values) */
static inline const void *J2CMap_keyAt(const J2CMap *m, int32_t idx) {
    if (!m) return NULL;
    int32_t k = 0;
    for (int32_t i = 0; i < m->cap; i++) if (m->e[i].used) { if (k == idx) return m->e[i].k; k++; }
    return NULL;
}
static inline void *J2CMap_valAt(const J2CMap *m, int32_t idx) {
    if (!m) return NULL;
    int32_t k = 0;
    for (int32_t i = 0; i < m->cap; i++) if (m->e[i].used) { if (k == idx) return m->e[i].v; k++; }
    return NULL;
}
/* mapa com chave String (compara por conteudo) */
typedef struct J2CStrMapEntry { char *k; void *v; bool used; } J2CStrMapEntry;
typedef struct J2CStrMap { int32_t n, cap; J2CStrMapEntry *e; } J2CStrMap;
static inline uint32_t J2C_shash(const char *s) { return (uint32_t)Str_hashCode(s) * 2654435761u; }
static inline J2CStrMap *J2CStrMap_new(void) { J2CStrMap *m = (J2CStrMap *)J2C_mem_calloc(1, sizeof(J2CStrMap)); if (!m) return NULL; m->cap = 8; m->e = (J2CStrMapEntry *)J2C_mem_calloc((size_t)m->cap, sizeof(J2CStrMapEntry)); if (!m->e) { J2C_mem_free(m); return NULL; } return m; }
static inline void J2CStrMap_put(J2CStrMap *m, const char *k, void *v) {
    if (!m || !k || !m->e) return;
    if ((m->n + 1) * 4 >= m->cap * 3) {
        if (m->cap > INT32_MAX / 2) return;
        int32_t oc = m->cap, nc = oc * 2; J2CStrMapEntry *oe = m->e;
        J2CStrMapEntry *ne = (J2CStrMapEntry *)J2C_mem_calloc((size_t)nc, sizeof(J2CStrMapEntry));
        if (!ne) return;
        for (int32_t i = 0; i < oc; i++) if (oe[i].used) {
            uint32_t j = J2C_shash(oe[i].k) & (uint32_t)(nc - 1);
            while (ne[j].used) j = (j + 1) & (uint32_t)(nc - 1);
            ne[j] = oe[i];
        }
        m->e = ne; m->cap = nc; J2C_mem_free(oe);
    }
    uint32_t j = J2C_shash(k) & (uint32_t)(m->cap - 1);
    while (m->e[j].used && strcmp(m->e[j].k, k)) j = (j + 1) & (uint32_t)(m->cap - 1);
    if (!m->e[j].used) { char *copy = J2C_mem_strdup(k); if (!copy) return; m->e[j].used = true; m->e[j].k = copy; m->n++; }
    m->e[j].v = v;
}
static inline void *J2CStrMap_get(const J2CStrMap *m, const char *k) {
    if (!m || !k) return NULL;
    uint32_t j = J2C_shash(k) & (uint32_t)(m->cap - 1);
    for (int32_t i = 0; i < m->cap; i++) {
        if (!m->e[j].used) return NULL;
        if (!strcmp(m->e[j].k, k)) return m->e[j].v;
        j = (j + 1) & (uint32_t)(m->cap - 1);
    }
    return NULL;
}
static inline bool J2CStrMap_has(const J2CStrMap *m, const char *k) {
    if (!m || !k) return false;
    uint32_t j = J2C_shash(k) & (uint32_t)(m->cap - 1);
    for (int32_t i = 0; i < m->cap; i++) {
        if (!m->e[j].used) return false;
        if (!strcmp(m->e[j].k, k)) return true;
        j = (j + 1) & (uint32_t)(m->cap - 1);
    }
    return false;
}
static inline int32_t J2CStrMap_size(const J2CStrMap *m) { return m ? m->n : 0; }
static inline void J2CStrMap_destroy(J2CStrMap *m) { if (m) { for (int32_t i=0;i<m->cap;i++) if (m->e[i].used) J2C_mem_free(m->e[i].k); J2C_mem_free(m->e); J2C_mem_free(m); } }
static inline const char *J2CStrMap_keyAt(const J2CStrMap *m, int32_t idx) {
    if (!m) return NULL;
    int32_t k = 0;
    for (int32_t i = 0; i < m->cap; i++) if (m->e[i].used) { if (k == idx) return m->e[i].k; k++; }
    return NULL;
}
static inline void *J2CStrMap_valAt(const J2CStrMap *m, int32_t idx) {
    if (!m) return NULL;
    int32_t k = 0;
    for (int32_t i = 0; i < m->cap; i++) if (m->e[i].used) { if (k == idx) return m->e[i].v; k++; }
    return NULL;
}

/* ---------- iterador ---------- */
typedef struct J2CIter { const J2CList *l; int32_t i; } J2CIter;
static inline J2CIter *J2CList_iter(const J2CList *l) { J2CIter *it = (J2CIter *)J2C_mem_calloc(1, sizeof(J2CIter)); if (it) it->l = l; return it; }
static inline bool J2CIter_hasNext(const J2CIter *it) { return it && it->l && it->i < it->l->n; }
static inline void *J2CIter_next(J2CIter *it) { return J2CIter_hasNext(it) ? it->l->v[it->i++] : NULL; }
/* Libera o iterador (Java tinha GC; sem isto cada laco `for (x : lista)` vaza 1 bloco). */
static inline void J2CIter_free(J2CIter *it) { if (it) J2C_mem_free(it); }
/* Iterator.remove(): remove o ultimo elemento devolvido por next() (a lista deixa de ser const para o laco). */
static inline void J2CIter_remove(J2CIter *it) {
    if (!it || !it->l || it->i <= 0) return;
    J2CList *l = (J2CList *)it->l; int32_t k = it->i - 1;
    for (int32_t j = k; j + 1 < l->n; j++) l->v[j] = l->v[j + 1];
    l->n--; it->i--;
}

/* ---------- utilidades ---------- */
static inline void J2C_arraycopy(const void *src, int32_t sp, void *dst, int32_t dp, int32_t n, size_t elem) {
    if (!src || !dst || n <= 0) return;
    memmove((char *)dst + (size_t)dp * elem, (const char *)src + (size_t)sp * elem, (size_t)n * elem);
}

/* ---------- misc ---------- */
/* System.currentTimeMillis/nanoTime: antes devolviam sempre 0 (o "sobrescrito pelo port" nunca existiu) -> todo intervalo medido em ms
 * dava 0: o toque no icone do modo equipe caia no cooldown de 350 ms e a troca por KO nunca vencia o atraso de 1,2 s. Agora: relogio
 * monotono do port (SystemClock_uptimeMillis -> ap_plat_ticks_ms) ancorado na hora real na primeira chamada (datas continuam plausiveis). */
int64_t J2C_millis(void);   /* src/core.c: uma base unica para todos os arquivos */
int64_t J2C_nanos(void);
static inline const char *J2C_boxstr(const void *p) { return p ? "obj" : "null"; }
static inline void J2C_arrfill(void *a, size_t elem, int32_t from, int32_t to, const void *val) {
    if (!a || !val) return;
    for (int32_t i = from; i < to && i < (int32_t)J2C_ALEN(a); i++) memcpy((char *)a + (size_t)i * elem, val, elem);
}
static inline J2CList *J2CMap_keys(const J2CMap *m) {
    J2CList *l = J2CList_new(); if (!m) return l;
    for (int32_t i = 0; i < m->cap; i++) if (m->e[i].used) J2CList_add(l, (void *)m->e[i].k);
    return l;
}
static inline J2CList *J2CMap_values(const J2CMap *m) {
    J2CList *l = J2CList_new(); if (!m) return l;
    for (int32_t i = 0; i < m->cap; i++) if (m->e[i].used) J2CList_add(l, m->e[i].v);
    return l;
}
static inline void J2CMap_clear(J2CMap *m) { if (m) { memset(m->e, 0, sizeof(J2CMapEntry) * (size_t)m->cap); m->n = 0; } }
static inline void J2CMap_destroy(J2CMap *m) { if (m) { J2C_mem_free(m->e); J2C_mem_free(m); } }
static inline void J2CList_trim(J2CList *l) { if (!l) return; if (!l->n) { J2C_mem_free(l->v); l->v = NULL; l->cap = 0; return; } if (l->n < l->cap) { void **nv = (void **)J2C_mem_realloc(l->v, (size_t)l->n * sizeof(void *)); if (nv) { l->v = nv; l->cap = l->n; } } }
static inline void J2CList_destroy(J2CList *l) { if (l) { J2C_mem_free(l->v); J2C_mem_free(l); } }

/* ---------- StringBuilder ---------- */
typedef struct J2CSB { char *s; int32_t n, cap; } J2CSB;
static inline J2CSB *J2CSB_new(void) { J2CSB *b = (J2CSB *)J2C_mem_calloc(1, sizeof(J2CSB)); if (!b) return NULL; b->cap = 48; b->s = (char *)J2C_mem_calloc(1, (size_t)b->cap); if (!b->s) { J2C_mem_free(b); return NULL; } return b; }
static inline J2CSB *J2CSB_append(J2CSB *b, const char *x) {
    if (!b) return b;
    const char *v = x ? x : "null";
    int32_t add = (int32_t)strlen(v);
    while (b->n + add + 1 > b->cap) { if (b->cap > INT32_MAX / 2) return b; int32_t nc = b->cap * 2; char *ns = (char *)J2C_mem_realloc(b->s, (size_t)nc); if (!ns) return b; b->s = ns; b->cap = nc; }
    memcpy(b->s + b->n, v, (size_t)add); b->n += add; b->s[b->n] = 0;
    return b;
}
static inline J2CSB *J2CSB_appendC(J2CSB *b, uint32_t c) {   /* char Java -> UTF-8 */
    char t[4] = {0};
    if (c < 0x80) t[0] = (char)c;
    else if (c < 0x800) { t[0] = (char)(0xC0 | (c >> 6)); t[1] = (char)(0x80 | (c & 63)); }
    else { t[0] = (char)(0xE0 | ((c >> 12) & 15)); t[1] = (char)(0x80 | ((c >> 6) & 63)); t[2] = (char)(0x80 | (c & 63)); }
    return J2CSB_append(b, t);
}
static inline J2CSB *J2CSB_appendI(J2CSB *b, long long v) { char t[24]; snprintf(t, sizeof t, "%lld", v); return J2CSB_append(b, t); }
static inline J2CSB *J2CSB_appendF(J2CSB *b, double v) { char t[32]; snprintf(t, sizeof t, "%g", v); return J2CSB_append(b, t); }
static inline J2CSB *J2CSB_appendB(J2CSB *b, int v) { return J2CSB_append(b, v ? "true" : "false"); }
static inline const char *J2CSB_str(const J2CSB *b) { return b && b->s ? b->s : ""; }
static inline int32_t J2CSB_len(const J2CSB *b) { return b ? b->n : 0; }
static inline void J2CSB_setLen(J2CSB *b, int32_t n) { if (b && n >= 0 && n <= b->cap - 1) { b->n = n; b->s[n] = 0; } }
static inline uint16_t J2CSB_charAt(const J2CSB *b, int32_t i) { return (b && i >= 0 && i < b->n) ? (uint16_t)(unsigned char)b->s[i] : 0; }

#define J2C_UNUSED(x) ((void)(x))

#endif /* J2C_RUNTIME_H */
