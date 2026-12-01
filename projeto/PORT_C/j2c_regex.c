/* j2c_regex.c - String.replaceAll / replaceFirst / matches para o subconjunto de regex que o jogo usa.
 *
 * Suportado: literais, `.`, `\s \S \d \D \w \W`, escapes (`\\ \. \/ ...`), classes `[abc] [^abc] [a-z] [\\/:*?"<>|]`,
 * quantificadores `* + ?` (gulosos, com retrocesso), ancoras `^` e `$`, flag `(?i)` no inicio.
 * Nao suportado (grupos, alternancia, {n,m}): devolve a string sem mudar e registra um aviso uma vez.
 * Substituicoes: so texto literal (sem $1). Strings novas vem da arena (J2C_stralloc), como as demais Str_*. */
#include "j2c_all.h"
#include <ctype.h>

typedef struct { const char *p; bool icase; } Re;

static bool re_class_match(const char *p, const char *end, int c, bool icase, bool neg) {
    bool ok = false;
    while (p < end) {
        int lo = (unsigned char)*p++;
        if (lo == '\\' && p < end) {
            int e = (unsigned char)*p++;
            if (e == 's') { if (isspace(c)) ok = true; continue; }
            if (e == 'd') { if (c >= '0' && c <= '9') ok = true; continue; }
            if (e == 'w') { if (isalnum(c) || c == '_') ok = true; continue; }
            lo = e == 'n' ? '\n' : e == 't' ? '\t' : e == 'r' ? '\r' : e;
        }
        int hi = lo;
        if (p + 1 < end && *p == '-') { p++; hi = (unsigned char)*p++; if (hi == '\\' && p < end) hi = (unsigned char)*p++; }
        if (c >= lo && c <= hi) ok = true;
        else if (icase) { int lc = tolower(c), uc = toupper(c); if ((lc >= lo && lc <= hi) || (uc >= lo && uc <= hi)) ok = true; }
    }
    return ok != neg;
}

/* Um atomo em p; devolve o ponteiro para depois dele (ou NULL se invalido). */
static const char *re_atom_end(const char *p) {
    if (*p == '\\') return p[1] ? p + 2 : NULL;
    if (*p == '[') { const char *q = p + 1; if (*q == '^') q++; if (*q == ']') q++; while (*q && *q != ']') { if (*q == '\\' && q[1]) q++; q++; } return *q ? q + 1 : NULL; }
    if (*p == '(' || *p == '|' || *p == '{' || *p == ')') return NULL;
    return p + 1;
}
static bool re_atom_match(const char *p, const char *pe, int c, bool icase) {
    if (c == 0) return false;
    if (*p == '.') return c != '\n';
    if (*p == '[') { bool neg = p[1] == '^'; return re_class_match(p + 1 + neg, pe - 1, c, icase, neg); }
    if (*p == '\\') {
        switch (p[1]) {
        case 's': return isspace(c) != 0; case 'S': return !isspace(c);
        case 'd': return c >= '0' && c <= '9'; case 'D': return !(c >= '0' && c <= '9');
        case 'w': return isalnum(c) || c == '_'; case 'W': return !(isalnum(c) || c == '_');
        case 'n': return c == '\n'; case 't': return c == '\t'; case 'r': return c == '\r';
        default: return c == (unsigned char)p[1] || (icase && tolower(c) == tolower((unsigned char)p[1]));
        }
    }
    return c == (unsigned char)*p || (icase && tolower(c) == tolower((unsigned char)*p));
}
/* Casa o padrao p com s a partir de s; devolve o fim do casamento ou NULL. `full`: exige fim da string. */
static const char *re_m(const char *p, const char *s, const char *sbase, bool icase, int *bad) {
    if (*p == 0) return s;
    if (*p == '^') return s == sbase ? re_m(p + 1, s, sbase, icase, bad) : NULL;
    if (*p == '$' && (p[1] == 0 || (p[1] == '$' && p[2] == 0))) return *s == 0 ? s : NULL;
    const char *ae = re_atom_end(p);
    if (!ae) { *bad = 1; return NULL; }
    char q = *ae;
    if (q == '*' || q == '+' || q == '?') {
        const char *rest = ae + 1; int mn = q == '+' ? 1 : 0, mx = q == '?' ? 1 : 0x7fffffff, n = 0;
        const char *e = s;
        while (n < mx && re_atom_match(p, ae, (unsigned char)*e, icase)) { e++; n++; }
        for (; n >= mn; n--, e--) { const char *r = re_m(rest, e, sbase, icase, bad); if (r || *bad) return r; if (n == 0) break; }
        return NULL;
    }
    if (!re_atom_match(p, ae, (unsigned char)*s, icase)) return NULL;
    return re_m(ae, s + 1, sbase, icase, bad);
}
static bool re_warned;
static const char *re_prep(const char *re, bool *icase) {
    *icase = false;
    if (re && !strncmp(re, "(?i)", 4)) { *icase = true; re += 4; }
    return re ? re : "";
}
static const char *re_unsupported(const char *re) {
    if (!re_warned) { re_warned = true; Log_wf("regex", "padrao nao suportado: %s", re); }
    return NULL;
}

bool Str_matches(const char *s, const char *re) {
    if (!s) return false;
    bool ic; const char *p = re_prep(re, &ic); int bad = 0;
    /* casamento completo: o padrao precisa consumir toda a string */
    size_t pl = strlen(p); char *full = J2C_stralloc(pl + 2); memcpy(full, p, pl); full[pl] = '$'; full[pl + 1] = 0;
    const char *e = re_m(full, s, s, ic, &bad);
    if (bad) { re_unsupported(re); return false; }
    return e != NULL;
}

static const char *replace_impl(const char *s, const char *re, const char *rep, bool all) {
    if (!s) return NULL;
    if (!rep) rep = "";
    bool ic; const char *p = re_prep(re, &ic); int bad = 0;
    size_t sl = strlen(s), rl = strlen(rep), cap = sl * (rl > 1 ? rl : 1) + 16, o = 0;
    char *d = J2C_stralloc(cap + 1); if (!d) return s;
    const char *c = s; bool did = false;
    while (*c) {
        const char *e = (all || !did) ? re_m(p, c, s, ic, &bad) : NULL;
        if (bad) { re_unsupported(re); return s; }
        if (e && e > c) {                                 /* casou texto nao vazio */
            if (o + rl > cap) { cap = (o + rl) * 2; char *nd = J2C_stralloc(cap + 1); if (!nd) return s; memcpy(nd, d, o); d = nd; }
            memcpy(d + o, rep, rl); o += rl; c = e; did = true;
        } else {
            if (o + 1 > cap) { cap *= 2; char *nd = J2C_stralloc(cap + 1); if (!nd) return s; memcpy(nd, d, o); d = nd; }
            d[o++] = *c++;
        }
    }
    d[o] = 0; return d;
}
const char *Str_replaceAll(const char *s, const char *re, const char *rep) { return replace_impl(s, re, rep, true); }
const char *Str_replaceFirst(const char *s, const char *re, const char *rep) { return replace_impl(s, re, rep, false); }
