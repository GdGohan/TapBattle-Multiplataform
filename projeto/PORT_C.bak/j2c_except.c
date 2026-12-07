/* j2c_except.c - ver j2c_except.h */
#include "j2c_all.h"
#include <errno.h>
#include <ctype.h>

/* Topo da pilha de quadros por thread (tabela pequena: o jogo usa poucas threads). */
#define J2C_EX_THREADS 32
static struct { uintptr_t tid; J2CExFrame *top; } g_ex[J2C_EX_THREADS];

static J2CExFrame **top_slot(bool create) {
    uintptr_t t = ap_plat_thread_id();
    for (int i = 0; i < J2C_EX_THREADS; i++) if (g_ex[i].tid == t && (g_ex[i].top || create)) return &g_ex[i].top;
    if (!create) return NULL;
    ap_plat_lock();
    for (int i = 0; i < J2C_EX_THREADS; i++) if (g_ex[i].tid == t) { ap_plat_unlock(); return &g_ex[i].top; }
    for (int i = 0; i < J2C_EX_THREADS; i++) if (!g_ex[i].top) { g_ex[i].tid = t; ap_plat_unlock(); return &g_ex[i].top; }
    ap_plat_unlock();
    Log_e("j2c", "excecoes: mais de 32 threads com try ativo");
    return NULL;
}

void J2C_ex_push(J2CExFrame *f, const int32_t *catches, int32_t n) {
    J2CExFrame **top = top_slot(true);
    f->catches = catches; f->ncatch = n; f->exc = NULL;
    f->prev = top ? *top : NULL;
    if (top) *top = f;
}

void J2C_ex_pop(J2CExFrame *f) {
    J2CExFrame **top = top_slot(false);
    if (!top || !*top) return;
    /* Normalmente f e o topo; se um quadro interno ficou para tras (saida nao prevista), desempilha ate f. */
    for (J2CExFrame *p = *top; p; p = p->prev) if (p == f) { *top = f->prev; return; }
}

static const struct { int32_t id, parent; const char *name; } EX[] = {
    { J2C_EX_Throwable, 0, "java.lang.Throwable" },
    { J2C_EX_Exception, J2C_EX_Throwable, "java.lang.Exception" },
    { J2C_EX_RuntimeException, J2C_EX_Exception, "java.lang.RuntimeException" },
    { J2C_EX_IllegalArgumentException, J2C_EX_RuntimeException, "java.lang.IllegalArgumentException" },
    { J2C_EX_NumberFormatException, J2C_EX_IllegalArgumentException, "java.lang.NumberFormatException" },
    { J2C_EX_IllegalStateException, J2C_EX_RuntimeException, "java.lang.IllegalStateException" },
    { J2C_EX_IndexOutOfBoundsException, J2C_EX_RuntimeException, "java.lang.IndexOutOfBoundsException" },
    { J2C_EX_NullPointerException, J2C_EX_RuntimeException, "java.lang.NullPointerException" },
    { J2C_EX_UnsupportedOperationException, J2C_EX_RuntimeException, "java.lang.UnsupportedOperationException" },
    { J2C_EX_ActivityNotFoundException, J2C_EX_RuntimeException, "android.content.ActivityNotFoundException" },
    { J2C_EX_IOException, J2C_EX_Exception, "java.io.IOException" },
    { J2C_EX_FileNotFoundException, J2C_EX_IOException, "java.io.FileNotFoundException" },
    { J2C_EX_EOFException, J2C_EX_IOException, "java.io.EOFException" },
    { J2C_EX_CharacterCodingException, J2C_EX_IOException, "java.nio.charset.CharacterCodingException" },
    { J2C_EX_UnsupportedEncodingException, J2C_EX_IOException, "java.io.UnsupportedEncodingException" },
    { J2C_EX_SocketException, J2C_EX_IOException, "java.net.SocketException" },
    { J2C_EX_InterruptedException, J2C_EX_Exception, "java.lang.InterruptedException" },
    { J2C_EX_IllegalAccessException, J2C_EX_Exception, "java.lang.IllegalAccessException" },
    { J2C_EX_NameNotFoundException, J2C_EX_Exception, "android.content.pm.PackageManager$NameNotFoundException" },
    { J2C_EX_Error, J2C_EX_Throwable, "java.lang.Error" },
    { J2C_EX_OutOfMemoryError, J2C_EX_Error, "java.lang.OutOfMemoryError" },
};
int32_t J2C_ex_parent(int32_t cls) { for (unsigned i = 0; i < sizeof EX / sizeof *EX; i++) if (EX[i].id == cls) return EX[i].parent; return 0; }
const char *J2C_ex_name(int32_t cls) { for (unsigned i = 0; i < sizeof EX / sizeof *EX; i++) if (EX[i].id == cls) return EX[i].name; return "java.lang.Throwable"; }

bool J2C_ex_is(const void *e, int32_t cls) {
    if (!e) return false;
    int32_t c = ((const J2CException *)e)->__cls;
    if (c >= 0) return J2C_isinst(e, cls) || cls == J2C_EX_Throwable || cls == J2C_EX_Exception;
    for (int i = 0; i < 16 && c; i++) { if (c == cls) return true; c = J2C_ex_parent(c); }
    return false;
}

static bool frame_catches(const J2CExFrame *f, const void *e) {
    for (int32_t i = 0; i < f->ncatch; i++) if (J2C_ex_is(e, f->catches[i])) return true;
    return false;
}

bool J2C_throw(void *exc) {
    if (!exc) exc = J2C_ex_new(J2C_EX_NullPointerException, "throw null");
    J2CExFrame **top = top_slot(false);
    J2CExFrame *f = top ? *top : NULL;
    for (; f; f = f->prev) if (frame_catches(f, exc)) break;
    if (!f) {
        static int logged;
        if (logged++ < 20) Log_ef("j2c", "excecao nao capturada (segue sem lancar): %s", J2C_ex_toString(exc));
        return false;
    }
    *top = f->prev;                 /* desempilha o alvo e todos acima dele */
    f->exc = exc;
    longjmp(f->jb, 1);
}

void *J2C_ex_new(int32_t cls, const char *msg) {
    J2CException *e = (J2CException *)J2C_mem_calloc(1, sizeof *e);
    if (!e) { static J2CException oom = { J2C_EX_OutOfMemoryError, "sem memoria", NULL }; return &oom; }
    e->__cls = cls; e->msg = msg ? Str_dup(msg) : NULL;
    return e;
}
const char *J2C_ex_getMessage(const void *e) { return e && ((const J2CException *)e)->__cls < 0 ? ((const J2CException *)e)->msg : NULL; }
const char *J2C_ex_toString(const void *e) {
    if (!e) return "null";
    const J2CException *x = (const J2CException *)e;
    if (x->__cls >= 0) return "java.lang.Exception";
    return x->msg ? J2C_concat(J2C_concat(J2C_ex_name(x->__cls), ": "), x->msg) : J2C_ex_name(x->__cls);
}
void J2C_ex_printStackTrace(const void *e) { Log_ef("j2c", "%s", J2C_ex_toString(e)); }
void **J2C_ex_stackTrace(const void *e) { (void)e; static void **arr; if (!arr) arr = J2C_NEWARR(void *, 1); return arr; }

/* ---- parse com NumberFormatException ---- */
static bool parse_long_strict(const char *s, int radix, int64_t lo, int64_t hi, int64_t *out) {
    if (!s || !*s) return false;
    const char *p = s; bool neg = false;
    if (*p == '-' || *p == '+') { neg = *p == '-'; p++; }
    if (!*p) return false;
    int64_t v = 0;
    for (; *p; p++) {
        int d = isdigit((unsigned char)*p) ? *p - '0' : isalpha((unsigned char)*p) ? tolower((unsigned char)*p) - 'a' + 10 : 99;
        if (d >= radix) return false;
        v = v * radix + d;
        if (v > (int64_t)hi + 1) return false;
    }
    if (neg) v = -v;
    if (v < lo || v > hi) return false;
    *out = v; return true;
}
static void nfe(const char *s) { J2C_THROW_IF_CAUGHT(J2C_EX_NumberFormatException, J2C_concat("For input string: ", s ? s : "null")); }
int32_t J2C_parseIntRadix(const char *s, int32_t radix) {
    int64_t v = 0;
    if (!parse_long_strict(s, radix, INT32_MIN, INT32_MAX, &v)) { nfe(s); return s ? (int32_t)strtol(s, NULL, radix) : 0; }
    return (int32_t)v;
}
int32_t J2C_parseInt(const char *s) { return J2C_parseIntRadix(s, 10); }
int64_t J2C_parseLong(const char *s) {
    int64_t v = 0;
    if (!parse_long_strict(s, 10, INT64_MIN + 1, INT64_MAX - 1, &v)) { nfe(s); return s ? strtoll(s, NULL, 10) : 0; }
    return v;
}
double J2C_parseDouble(const char *s) {
    if (s) { while (isspace((unsigned char)*s)) s++; }          /* Double.parseDouble aceita espacos nas pontas */
    char *end = NULL; double v = s ? strtod(s, &end) : 0;
    if (!s || end == s) { nfe(s); return 0; }
    while (end && isspace((unsigned char)*end)) end++;
    if (end && *end && !((*end == 'f' || *end == 'F' || *end == 'd' || *end == 'D') && !end[1])) nfe(s);
    return v;
}
float J2C_parseFloat(const char *s) { return (float)J2C_parseDouble(s); }
