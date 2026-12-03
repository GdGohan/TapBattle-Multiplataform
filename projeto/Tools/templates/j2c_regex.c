/* j2c_regex.c - motor de regex do port (java.util.regex / String.matches / replaceAll / split).
 *
 * Backtracking com grupos de captura numerados como no Java (0 = casamento inteiro, 1.. = grupos na ordem do '(').
 * Suportado: literais, `.`, `\d \D \s \S \w \W \b \B`, escapes (`\. \\ \/ \n \t \r \f`), `\Q..\E`,
 * classes `[abc] [^abc] [a-z] [\d\s]`, grupos `( )` e `(?: )`, alternancia `|`, quantificadores `* + ? {n} {n,} {n,m}`
 * gulosos, preguicosos (`*?`) e possessivos (tratados como gulosos), ancoras `^ $`, flag `(?i)`.
 * `.` e classes negadas consomem um caractere UTF-8 inteiro (as strings do port sao UTF-8).
 *
 * Padroes compilados ficam num cache (o jogo chama Pattern.compile / split("\\s+") dentro de lacos): a entrada e imutavel
 * depois de publicada, entao varias threads podem ler ao mesmo tempo; uma corrida na publicacao so perde a entrada.
 * Strings novas vem da arena (J2C_stralloc), como as demais Str_*. */
#include "j2c_all.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

enum { RX_CHAR, RX_ANY, RX_SET, RX_BOL, RX_EOL, RX_WORDB, RX_NWORDB, RX_GROUP };

typedef struct {
    uint8_t op, lazy;
    int16_t min, max;          /* quantificador (1,1 sem quantificador); max -1 = infinito */
    int16_t next;              /* proximo no da sequencia (-1 = fim da sequencia) */
    int16_t cap;               /* RX_GROUP: indice de captura (0 = sem captura) */
    int16_t alt0, nalt;        /* RX_GROUP: alternativas em rx->alts[alt0 .. alt0+nalt) */
    int16_t set;               /* RX_SET */
    uint8_t c, neg;            /* RX_CHAR / RX_SET negada */
} RxNode;

struct J2CRx {
    char *src;
    bool icase, dotall, ok;
    int16_t first, ngroups, nn, nalts, nsets;
    RxNode *n;
    int16_t *alts;
    uint8_t (*sets)[32];
};

/* ---------------------------------------------------------------- compilacao */

typedef struct { J2CRx *rx; const char *p; int capN, capA, capS; bool err; } RxP;

static int rx_node(RxP *P, int op) {
    J2CRx *rx = P->rx;
    if (rx->nn >= P->capN) { P->err = true; return -1; }
    RxNode *d = &rx->n[rx->nn];
    memset(d, 0, sizeof *d);
    d->op = (uint8_t)op; d->min = 1; d->max = 1; d->next = -1;
    return rx->nn++;
}
static int rx_newset(RxP *P) {
    if (P->rx->nsets >= P->capS) { P->err = true; return -1; }
    memset(P->rx->sets[P->rx->nsets], 0, 32);
    return P->rx->nsets++;
}
static void set_add(uint8_t *s, int c) { s[(c >> 3) & 31] |= (uint8_t)(1 << (c & 7)); }
static bool set_has(const uint8_t *s, int c) { return (s[(c >> 3) & 31] >> (c & 7)) & 1; }
static void set_class(uint8_t *s, int k, bool neg) {     /* \d \s \w (e negacoes) dentro do conjunto */
    for (int c = 0; c < 256; c++) {
        bool in = k == 'd' ? (c >= '0' && c <= '9') : k == 's' ? (c == ' ' || (c >= 9 && c <= 13)) : (isalnum(c) && c < 128) || c == '_';
        if (in != neg) set_add(s, c);
    }
}
static int esc_char(int e) { return e == 'n' ? '\n' : e == 't' ? '\t' : e == 'r' ? '\r' : e == 'f' ? '\f' : e == '0' ? 0 : e; }

static int rx_alt(RxP *P, int16_t *alt0, int16_t *nalt);

/* Uma sequencia ate '|', ')' ou fim; devolve o 1o no (-1 = vazia). */
static int rx_seq(RxP *P) {
    int head = -1, prev = -1;
    while (*P->p && *P->p != '|' && *P->p != ')' && !P->err) {
        const char *p = P->p;
        int ni = -1;
        if (p[0] == '\\' && p[1] == 'Q') {                       /* \Q...\E: literal */
            p += 2;
            const char *e = strstr(p, "\\E"); if (!e) e = p + strlen(p);
            for (; p < e; p++) {
                int k = rx_node(P, RX_CHAR); if (k < 0) return head;
                P->rx->n[k].c = (uint8_t)*p;
                if (prev >= 0) P->rx->n[prev].next = (int16_t)k; else head = k;
                prev = k;
            }
            P->p = *e ? e + 2 : e;
            continue;
        }
        if (*p == '(') {
            ni = rx_node(P, RX_GROUP); if (ni < 0) return head;
            p++;
            if (p[0] == '?' && p[1] == ':') p += 2;
            else if (p[0] == '?' && p[1] == 'i' && p[2] == ')') { P->rx->icase = true; P->p = p + 3; P->rx->nn--; continue; }
            else P->rx->n[ni].cap = ++P->rx->ngroups;
            P->p = p;
            int16_t a0, na;
            rx_alt(P, &a0, &na);
            P->rx->n[ni].alt0 = a0; P->rx->n[ni].nalt = na;
            if (*P->p != ')') { P->err = true; return head; }
            p = P->p + 1;
        } else if (*p == '[') {
            ni = rx_node(P, RX_SET); int si = rx_newset(P); if (ni < 0 || si < 0) return head;
            P->rx->n[ni].set = (int16_t)si;
            uint8_t *s = P->rx->sets[si];
            p++;
            if (*p == '^') { P->rx->n[ni].neg = 1; p++; }
            bool firstc = true;
            while (*p && (*p != ']' || firstc)) {
                firstc = false;
                int lo;
                if (*p == '\\' && p[1]) {
                    int e = (unsigned char)p[1];
                    if (strchr("dswDSW", e)) { set_class(s, tolower(e), isupper(e) != 0); p += 2; continue; }
                    lo = esc_char(e); p += 2;
                } else if (*p == '[') { p++; continue; }                 /* [[...]]: uniao simples */
                else lo = (unsigned char)*p++;
                int hi = lo;
                if (*p == '-' && p[1] && p[1] != ']') {
                    p++;
                    if (*p == '\\' && p[1]) { hi = esc_char((unsigned char)p[1]); p += 2; } else hi = (unsigned char)*p++;
                }
                for (int c = lo; c <= hi && c < 256; c++) set_add(s, c);
            }
            if (*p != ']') { P->err = true; return head; }
            p++;
        } else if (*p == '\\' && p[1]) {
            int e = (unsigned char)p[1];
            if (strchr("dswDSW", e)) {
                ni = rx_node(P, RX_SET); int si = rx_newset(P); if (ni < 0 || si < 0) return head;
                P->rx->n[ni].set = (int16_t)si;
                set_class(P->rx->sets[si], tolower(e), false);
                P->rx->n[ni].neg = isupper(e) ? 1 : 0;
            } else if (e == 'b' || e == 'B') {
                ni = rx_node(P, e == 'b' ? RX_WORDB : RX_NWORDB);
            } else {
                ni = rx_node(P, RX_CHAR); if (ni >= 0) P->rx->n[ni].c = (uint8_t)esc_char(e);
            }
            p += 2;
        } else if (*p == '.') { ni = rx_node(P, RX_ANY); p++; }
        else if (*p == '^') { ni = rx_node(P, RX_BOL); p++; }
        else if (*p == '$') { ni = rx_node(P, RX_EOL); p++; }
        else { ni = rx_node(P, RX_CHAR); if (ni >= 0) P->rx->n[ni].c = (uint8_t)*p; p++; }
        if (ni < 0) return head;
        /* quantificador */
        RxNode *d = &P->rx->n[ni];
        if (*p == '*' || *p == '+' || *p == '?' || (*p == '{' && isdigit((unsigned char)p[1]))) {
            if (*p == '*') { d->min = 0; d->max = -1; p++; }
            else if (*p == '+') { d->min = 1; d->max = -1; p++; }
            else if (*p == '?') { d->min = 0; d->max = 1; p++; }
            else {
                char *e; long a = strtol(p + 1, &e, 10), b = a;
                if (*e == ',') { if (e[1] == '}') { b = -1; e++; } else b = strtol(e + 1, &e, 10); }
                if (*e != '}') { P->err = true; return head; }
                d->min = (int16_t)a; d->max = (int16_t)b; p = e + 1;
            }
            if (*p == '?') { d->lazy = 1; p++; } else if (*p == '+') p++;
        }
        P->p = p;
        if (prev >= 0) P->rx->n[prev].next = (int16_t)ni; else head = ni;
        prev = ni;
    }
    return head;
}

static int rx_alt(RxP *P, int16_t *alt0, int16_t *nalt) {
    int16_t tmp[64]; int na = 0;
    for (;;) {
        int h = rx_seq(P);
        if (na < 64) tmp[na++] = (int16_t)h; else P->err = true;
        if (*P->p != '|' || P->err) break;
        P->p++;
    }
    if (P->rx->nalts + na > P->capA) { P->err = true; *alt0 = 0; *nalt = 0; return 0; }
    *alt0 = P->rx->nalts;
    for (int i = 0; i < na; i++) P->rx->alts[P->rx->nalts++] = tmp[i];
    *nalt = (int16_t)na;
    return 0;
}

static J2CRx *rx_compile_raw(const char *src, int32_t flags) {
    size_t L = strlen(src);
    int capN = (int)L + 2, capA = (int)L + 2, capS = (int)L / 2 + 2;
    size_t sz = sizeof(J2CRx) + (size_t)capN * sizeof(RxNode) + (size_t)capA * sizeof(int16_t) + (size_t)capS * 32 + L + 1 + 8;
    char *mem = (char *)calloc(1, sz);
    if (!mem) return NULL;
    J2CRx *rx = (J2CRx *)mem;
    char *q = mem + sizeof(J2CRx);
    rx->n = (RxNode *)q; q += (size_t)capN * sizeof(RxNode);
    rx->sets = (uint8_t (*)[32])q; q += (size_t)capS * 32;
    rx->alts = (int16_t *)q; q += (size_t)capA * sizeof(int16_t);
    rx->src = q; memcpy(rx->src, src, L + 1);
    rx->icase = (flags & 2) != 0; rx->dotall = (flags & 32) != 0;
    RxP P = { rx, src, capN, capA, capS, false };
    if (!strncmp(P.p, "(?i)", 4)) { rx->icase = true; P.p += 4; }
    /* raiz: grupo sem captura com as alternativas de nivel 0 */
    int root = rx_node(&P, RX_GROUP);
    int16_t a0 = 0, na = 0;
    rx_alt(&P, &a0, &na);
    if (root >= 0) { rx->n[root].alt0 = a0; rx->n[root].nalt = na; }
    rx->first = (int16_t)root;
    rx->ok = !P.err && *P.p == 0 && rx->ngroups < J2C_RX_MAXG;
    if (!rx->ok) Log_wf("regex", "padrao nao suportado: %s", src);
    return rx;
}

/* cache de padroes: chave = ponteiro + conteudo (os padroes do jogo sao literais) */
#define RX_CACHE 128
typedef struct { const char *key; J2CRx *rx; int32_t flags; } RxSlot;
static RxSlot *volatile g_rxCache[RX_CACHE];

J2CRx *j2c_rx_compile(const char *src, int32_t flags) {
    if (!src) src = "";
    unsigned h = 2166136261u;
    for (const char *p = src; *p; p++) h = (h ^ (unsigned char)*p) * 16777619u;
    h ^= (unsigned)flags * 0x9e37u;
    RxSlot *s = g_rxCache[h % RX_CACHE];
    if (s && s->flags == flags && !strcmp(s->rx->src, src)) return s->rx;
    J2CRx *rx = rx_compile_raw(src, flags);
    if (!rx) return NULL;
    RxSlot *ns = (RxSlot *)malloc(sizeof(RxSlot));
    if (ns) { ns->key = rx->src; ns->rx = rx; ns->flags = flags; g_rxCache[h % RX_CACHE] = ns; }   /* a entrada anterior fica (pode estar em uso) */
    return rx;
}
int32_t j2c_rx_groups(const J2CRx *rx) { return rx ? rx->ngroups : 0; }
bool j2c_rx_ok(const J2CRx *rx) { return rx && rx->ok; }

/* ---------------------------------------------------------------- execucao */

typedef struct RxK RxK;
struct RxK { int16_t gi; int start; int count; const RxK *up; };   /* fim de uma iteracao do grupo gi */

typedef struct {
    const J2CRx *rx;
    const unsigned char *s;
    int len;
    bool full;                 /* matches(): exige casar ate o fim */
    int32_t cs[J2C_RX_MAXG], ce[J2C_RX_MAXG];
    int end;
    long steps;                /* limite contra retrocesso explosivo */
} RxM;

static int cp_len(const unsigned char *s, int i, int len) {     /* tamanho do caractere UTF-8 em i */
    unsigned c = s[i]; int n = c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
    return i + n <= len ? n : len - i;
}
static bool is_word(int c) { return c < 128 && (isalnum(c) || c == '_'); }

/* Casa UM atomo simples em i; devolve quantos bytes consumiu (0 = nao casou). */
static int atom1(const RxM *M, const RxNode *d, int i) {
    if (i >= M->len) return 0;
    int c = M->s[i];
    switch (d->op) {
    case RX_CHAR:
        if (c == d->c) return 1;
        if (M->rx->icase && tolower(c) == tolower(d->c)) return 1;
        return 0;
    case RX_ANY:
        return (!M->rx->dotall && (c == '\n' || c == '\r')) ? 0 : cp_len(M->s, i, M->len);
    case RX_SET: {
        bool in = set_has(M->rx->sets[d->set], c);
        if (!in && M->rx->icase) in = set_has(M->rx->sets[d->set], tolower(c)) || set_has(M->rx->sets[d->set], toupper(c));
        if (in == (bool)d->neg) return 0;
        return d->neg ? cp_len(M->s, i, M->len) : 1;
    }
    }
    return 0;
}

static bool rx_m(RxM *M, int ni, int i, const RxK *k);

static bool rx_cont(RxM *M, int i, const RxK *k);

static bool rx_group(RxM *M, int gi, int i, int count, const RxK *k) {
    const RxNode *g = &M->rx->n[gi];
    bool canMore = g->max < 0 || count < g->max, canStop = count >= g->min;
    for (int pass = 0; pass < 2; pass++) {
        bool tryMore = (pass == 0) != (bool)g->lazy;
        if (tryMore) {
            if (!canMore) continue;
            RxK f = { (int16_t)gi, i, count, k };
            for (int a = 0; a < g->nalt; a++)
                if (rx_m(M, M->rx->alts[g->alt0 + a], i, &f)) return true;
        } else {
            if (canStop && rx_m(M, g->next, i, k)) return true;
        }
    }
    return false;
}

/* fim de uma sequencia: fecha a iteracao do grupo do topo da pilha de continuacoes */
static bool rx_cont(RxM *M, int i, const RxK *k) {
    if (!k) {
        if (M->full && i != M->len) return false;
        M->end = i; return true;
    }
    const RxNode *g = &M->rx->n[k->gi];
    int c = g->cap, os = 0, oe = 0;
    if (c) { os = M->cs[c]; oe = M->ce[c]; M->cs[c] = k->start; M->ce[c] = i; }
    bool ok;
    if (i == k->start && k->count + 1 >= g->min) ok = rx_m(M, g->next, i, k->up);   /* iteracao vazia: nao repete */
    else ok = rx_group(M, k->gi, i, k->count + 1, k->up);
    if (!ok && c) { M->cs[c] = os; M->ce[c] = oe; }
    return ok;
}

static bool rx_m(RxM *M, int ni, int i, const RxK *k) {
    for (;;) {
        if (++M->steps > 2000000) return false;
        if (ni < 0) return rx_cont(M, i, k);
        const RxNode *d = &M->rx->n[ni];
        switch (d->op) {
        case RX_BOL: if (i != 0) return false; ni = d->next; continue;
        case RX_EOL: if (i != M->len && !(i == M->len - 1 && M->s[i] == '\n')) return false; ni = d->next; continue;
        case RX_WORDB: case RX_NWORDB: {
            bool a = i > 0 && is_word(M->s[i - 1]), b = i < M->len && is_word(M->s[i]);
            if ((a != b) != (d->op == RX_WORDB)) return false;
            ni = d->next; continue;
        }
        case RX_GROUP: return rx_group(M, ni, i, 0, k);
        default: break;
        }
        if (d->min == 1 && d->max == 1) {                         /* atomo simples: sem recursao */
            int w = atom1(M, d, i);
            if (!w) return false;
            i += w; ni = d->next; continue;
        }
        int maxc = d->max < 0 ? 0x7fffffff : d->max;
        if (d->lazy) {
            int n = 0, p = i;
            for (;;) {
                if (n >= d->min && rx_m(M, d->next, p, k)) return true;
                if (n >= maxc) return false;
                int w = atom1(M, d, p); if (!w) return false;
                p += w; n++;
            }
        }
        int n = 0, p = i;
        while (n < maxc) { int w = atom1(M, d, p); if (!w) break; p += w; n++; }
        for (; n >= d->min; n--) {
            if (rx_m(M, d->next, p, k)) return true;
            if (n == 0) break;
            do p--; while (p > i && (M->s[p] & 0xC0) == 0x80);   /* volta um caractere UTF-8 */
        }
        return false;
    }
}

/* Procura a partir de `from`. full: o casamento precisa comecar em `from` e ir ate o fim (String.matches / Matcher.matches).
 * Preenche s[0..ng], e[0..ng] (-1 = grupo nao participou). */
bool j2c_rx_exec(const J2CRx *rx, const char *text, int32_t len, int32_t from, bool full, bool anchored, int32_t *s, int32_t *e) {
    if (!rx || !rx->ok || !text) return false;
    RxM M; M.rx = rx; M.s = (const unsigned char *)text; M.len = len; M.full = full;
    for (int st = from; st <= len; st++) {
        for (int g = 0; g <= rx->ngroups; g++) { M.cs[g] = -1; M.ce[g] = -1; }
        M.steps = 0;
        if (rx_m(&M, rx->first, st, NULL)) {
            s[0] = st; e[0] = M.end;
            for (int g = 1; g <= rx->ngroups; g++) { s[g] = M.cs[g]; e[g] = M.ce[g]; }
            return true;
        }
        if (full || anchored) return false;
        if (st < len) while (st + 1 < len && (M.s[st + 1] & 0xC0) == 0x80) st++;   /* proximo inicio de caractere */
    }
    return false;
}

/* ---------------------------------------------------------------- API de String */

static J2CRx *rx_get(const char *re) { return j2c_rx_compile(re ? re : "", 0); }

bool Str_matches(const char *s, const char *re) {
    if (!s) return false;
    int32_t gs[J2C_RX_MAXG], ge[J2C_RX_MAXG];
    return j2c_rx_exec(rx_get(re), s, (int32_t)strlen(s), 0, true, true, gs, ge);
}

/* Texto de substituicao do Java: $n = grupo n, \x = x literal. */
static size_t rep_expand(char *d, const char *rep, const char *src, const int32_t *gs, const int32_t *ge, int ng) {
    size_t o = 0;
    for (const char *r = rep; *r; r++) {
        if (*r == '\\' && r[1]) { r++; if (d) d[o] = *r; o++; continue; }
        if (*r == '$' && isdigit((unsigned char)r[1])) {
            int g = r[1] - '0'; r++;
            while (isdigit((unsigned char)r[1]) && g * 10 + (r[1] - '0') <= ng) { g = g * 10 + (r[1] - '0'); r++; }
            if (g <= ng && gs[g] >= 0) { size_t n = (size_t)(ge[g] - gs[g]); if (d) memcpy(d + o, src + gs[g], n); o += n; }
            continue;
        }
        if (d) d[o] = *r;
        o++;
    }
    return o;
}

const char *j2c_rx_replace(const J2CRx *rx, const char *s, const char *rep, bool all) {
    if (!s) return NULL;
    if (!rep) rep = "";
    if (!rx || !rx->ok) return s;
    int32_t len = (int32_t)strlen(s), gs[J2C_RX_MAXG], ge[J2C_RX_MAXG];
    bool simple = !strchr(rep, '$') && !strchr(rep, '\\');
    size_t rl = strlen(rep), cap = (size_t)len + 16, o = 0;
    char *d = J2C_stralloc(cap + 1); if (!d) return s;
    int32_t pos = 0, from = 0;
    bool did = false;
    while (from <= len && (all || !did) && j2c_rx_exec(rx, s, len, from, false, false, gs, ge)) {
        size_t need = (size_t)(gs[0] - pos) + (simple ? rl : rep_expand(NULL, rep, s, gs, ge, rx->ngroups));
        if (o + need > cap) { cap = (o + need) * 2 + 16; char *nd = J2C_stralloc(cap + 1); if (!nd) return s; memcpy(nd, d, o); d = nd; }
        memcpy(d + o, s + pos, (size_t)(gs[0] - pos)); o += (size_t)(gs[0] - pos);
        if (simple) { memcpy(d + o, rep, rl); o += rl; } else o += rep_expand(d + o, rep, s, gs, ge, rx->ngroups);
        pos = ge[0];
        did = true;
        if (ge[0] == gs[0]) {                                     /* casamento vazio: copia um caractere e anda */
            if (ge[0] >= len) { from = len + 1; break; }
            int w = cp_len((const unsigned char *)s, ge[0], len);
            if (o + (size_t)w > cap) { cap = (o + (size_t)w) * 2 + 16; char *nd = J2C_stralloc(cap + 1); if (!nd) return s; memcpy(nd, d, o); d = nd; }
            memcpy(d + o, s + ge[0], (size_t)w); o += (size_t)w;
            pos = ge[0] + w; from = pos;
        } else from = ge[0];
    }
    if (!did) return s;
    size_t tail = (size_t)(len - (pos > len ? len : pos));
    if (o + tail > cap) { cap = o + tail; char *nd = J2C_stralloc(cap + 1); if (!nd) return s; memcpy(nd, d, o); d = nd; }
    if (pos < len) { memcpy(d + o, s + pos, tail); o += tail; }
    d[o] = 0;
    return d;
}

const char *Str_replaceAll(const char *s, const char *re, const char *rep) { return j2c_rx_replace(rx_get(re), s, rep, true); }
const char *Str_replaceFirst(const char *s, const char *re, const char *rep) { return j2c_rx_replace(rx_get(re), s, rep, false); }

/* String.split(regex, limit) do Java: separador de 1 caractere comum (ou "\\x" com x nao alfanumerico) e literal;
 * o resto e regex. limit 0 remove as strings vazias do fim; casamento vazio no inicio nao gera string vazia. */
const char **Str_splitLimit(const char *s, const char *sep, int32_t limit) {
    if (!s) return NULL;
    if (!sep) sep = "";
    int32_t len = (int32_t)strlen(s);
    const char *lit = NULL; size_t litLen = 0;
    char one[2] = { 0, 0 };
    if (sep[0] && !sep[1] && !strchr(".$|()[{^?*+\\", sep[0])) { lit = sep; litLen = 1; }
    else if (sep[0] == '\\' && sep[1] && !sep[2] && !isalnum((unsigned char)sep[1])) { one[0] = sep[1]; lit = one; litLen = 1; }
    J2CRx *rx = lit ? NULL : rx_get(sep);
    if (!lit && (!rx || !rx->ok)) { const char **r = (const char **)J2C_arrnew(sizeof(char *), 1); r[0] = s; return r; }
    /* 1a passada conta, 2a preenche */
    int32_t *cut0 = NULL, *cut1 = NULL, ncut = 0, capc = 0;
    int32_t pos = 0, from = 0, gs[J2C_RX_MAXG], ge[J2C_RX_MAXG];
    while (limit <= 0 || ncut + 1 < limit) {
        int32_t a, b;
        if (lit) {
            const char *q = from <= len ? strstr(s + from, lit) : NULL;
            if (!q) break;
            a = (int32_t)(q - s); b = a + (int32_t)litLen;
        } else {
            if (from > len || !j2c_rx_exec(rx, s, len, from, false, false, gs, ge)) break;
            a = gs[0]; b = ge[0];
            if (b == a) {                                          /* separador vazio */
                if (a == 0) { from = cp_len((const unsigned char *)s, 0, len); if (len == 0) break; continue; }
                if (a >= len) break;
            }
        }
        if (ncut == capc) {
            capc = capc ? capc * 2 : 16;
            int32_t *n0 = (int32_t *)realloc(cut0, (size_t)capc * sizeof(int32_t)), *n1 = (int32_t *)realloc(cut1, (size_t)capc * sizeof(int32_t));
            if (!n0 || !n1) { free(n0 ? n0 : cut0); free(n1 ? n1 : cut1); return NULL; }
            cut0 = n0; cut1 = n1;
        }
        cut0[ncut] = a; cut1[ncut] = b; ncut++;
        pos = b;
        from = b > a ? b : b + cp_len((const unsigned char *)s, b, len);
    }
    (void)pos;
    int32_t n = ncut + 1;
    if (len == 0) n = 1;                                           /* "".split(x) == [""] */
    else if (limit == 0) {
        while (n > 0) {
            int32_t st = (n - 1 == 0) ? 0 : cut1[n - 2], en = (n - 1 < ncut) ? cut0[n - 1] : len;
            if (en > st) break;
            n--;
        }
        if (n == 0) { free(cut0); free(cut1); return (const char **)J2C_arrnew(sizeof(char *), 0); }
    }
    const char **r = (const char **)J2C_arrnew(sizeof(char *), (size_t)n);
    for (int32_t i = 0; i < n; i++) {
        int32_t st = i == 0 ? 0 : cut1[i - 1], en = i < ncut ? cut0[i] : len;
        if (len == 0) { st = 0; en = 0; }
        char *d = (char *)J2C_mem_malloc((size_t)(en - st) + 1);
        memcpy(d, s + st, (size_t)(en - st)); d[en - st] = 0;
        r[i] = d;
    }
    free(cut0); free(cut1);
    return r;
}
