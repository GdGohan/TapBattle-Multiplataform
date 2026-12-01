/* j2c_xml.c - DOM XML minimo (ver include/jdk_xml.h). Suporta: prologo <?...?>, DOCTYPE (ignorado), comentarios, CDATA,
 * elementos com atributos ('..' ou ".."), texto, entidades (&lt; &gt; &amp; &quot; &apos; &#N; &#xH;). Sem namespaces. */
#include "j2c_all.h"
#include <ctype.h>

typedef struct { const char *p, *end; bool bad; } XP;

static char *xdup(const char *s, size_t n) { char *d = (char *)malloc(n + 1); if (d) { memcpy(d, s, n); d[n] = 0; } return d; }
static void put_utf8(char **o, unsigned cp) {
    char *d = *o;
    if (cp < 0x80) *d++ = (char)cp;
    else if (cp < 0x800) { *d++ = (char)(0xC0 | (cp >> 6)); *d++ = (char)(0x80 | (cp & 63)); }
    else if (cp < 0x10000) { *d++ = (char)(0xE0 | (cp >> 12)); *d++ = (char)(0x80 | ((cp >> 6) & 63)); *d++ = (char)(0x80 | (cp & 63)); }
    else { *d++ = (char)(0xF0 | (cp >> 18)); *d++ = (char)(0x80 | ((cp >> 12) & 63)); *d++ = (char)(0x80 | ((cp >> 6) & 63)); *d++ = (char)(0x80 | (cp & 63)); }
    *o = d;
}
/* decodifica entidades de [s, s+n) */
static char *xdecode(const char *s, size_t n) {
    char *d = (char *)malloc(n * 4 + 1), *o = d; if (!d) return NULL;
    for (size_t i = 0; i < n;) {
        if (s[i] != '&') { *o++ = s[i++]; continue; }
        const char *semi = memchr(s + i, ';', n - i);
        if (!semi || semi - (s + i) > 10) { *o++ = s[i++]; continue; }
        size_t l = (size_t)(semi - (s + i)) - 1; const char *e = s + i + 1;
        if (l == 2 && !memcmp(e, "lt", 2)) *o++ = '<';
        else if (l == 2 && !memcmp(e, "gt", 2)) *o++ = '>';
        else if (l == 3 && !memcmp(e, "amp", 3)) *o++ = '&';
        else if (l == 4 && !memcmp(e, "quot", 4)) *o++ = '"';
        else if (l == 4 && !memcmp(e, "apos", 4)) *o++ = '\'';
        else if (l >= 2 && e[0] == '#') { unsigned cp = (e[1] == 'x' || e[1] == 'X') ? (unsigned)strtoul(e + 2, NULL, 16) : (unsigned)strtoul(e + 1, NULL, 10); put_utf8(&o, cp); }
        else { *o++ = s[i++]; continue; }
        i = (size_t)(semi - s) + 1;
    }
    *o = 0; return d;
}
static Element *enew(int kind) { Element *e = (Element *)calloc(1, sizeof(Element)); if (e) e->kind = kind; return e; }
static void eadd(Element *p, Element *c) {
    if (p->nch == p->cch) { int32_t nc = p->cch ? p->cch * 2 : 4; Element **nv = (Element **)realloc(p->ch, (size_t)nc * sizeof *nv); if (!nv) return; p->ch = nv; p->cch = nc; }
    c->parent = p; p->ch[p->nch++] = c;
}
static void skip_ws(XP *x) { while (x->p < x->end && isspace((unsigned char)*x->p)) x->p++; }
static bool starts(XP *x, const char *s) { size_t n = strlen(s); return (size_t)(x->end - x->p) >= n && !memcmp(x->p, s, n); }
static void skip_to(XP *x, const char *s) { size_t n = strlen(s); while (x->p < x->end && !starts(x, s)) x->p++; x->p += (x->p < x->end) ? n : 0; if (x->p > x->end) x->p = x->end; }
static bool name_char(char c) { return isalnum((unsigned char)c) || c == '_' || c == '-' || c == ':' || c == '.' || (unsigned char)c >= 0x80; }

static Element *parse_elem(XP *x, int depth);
/* conteudo de `parent` ate o fecha-tag */
static void parse_content(XP *x, Element *parent, int depth) {
    while (x->p < x->end && !x->bad) {
        if (starts(x, "</")) return;
        if (starts(x, "<!--")) { x->p += 4; skip_to(x, "-->"); continue; }
        if (starts(x, "<![CDATA[")) {
            x->p += 9; const char *s = x->p; skip_to(x, "]]>");
            Element *t = enew(3); if (t) { t->text = xdup(s, (size_t)(x->p - s) >= 3 ? (size_t)(x->p - s) - 3 : 0); eadd(parent, t); }
            continue;
        }
        if (starts(x, "<?")) { x->p += 2; skip_to(x, "?>"); continue; }
        if (*x->p == '<') { Element *c = parse_elem(x, depth + 1); if (c) eadd(parent, c); else return; continue; }
        const char *s = x->p; while (x->p < x->end && *x->p != '<') x->p++;
        Element *t = enew(3); if (t) { t->text = xdecode(s, (size_t)(x->p - s)); eadd(parent, t); }
    }
}
static Element *parse_elem(XP *x, int depth) {
    if (depth > 200 || *x->p != '<') { x->bad = true; return NULL; }
    x->p++; const char *s = x->p; while (x->p < x->end && name_char(*x->p)) x->p++;
    if (x->p == s) { x->bad = true; return NULL; }
    Element *e = enew(1); if (!e) { x->bad = true; return NULL; }
    e->name = xdup(s, (size_t)(x->p - s));
    for (;;) {
        skip_ws(x);
        if (x->p >= x->end) { x->bad = true; return e; }
        if (starts(x, "/>")) { x->p += 2; return e; }
        if (*x->p == '>') { x->p++; break; }
        const char *a = x->p; while (x->p < x->end && name_char(*x->p)) x->p++;
        if (x->p == a) { x->bad = true; return e; }
        char *an = xdup(a, (size_t)(x->p - a)); skip_ws(x);
        char *av = NULL;
        if (x->p < x->end && *x->p == '=') {
            x->p++; skip_ws(x);
            if (x->p < x->end && (*x->p == '"' || *x->p == '\'')) {
                char q = *x->p++; const char *v = x->p; while (x->p < x->end && *x->p != q) x->p++;
                av = xdecode(v, (size_t)(x->p - v)); if (x->p < x->end) x->p++;
            }
        }
        if (!av) av = xdup("", 0);
        char **nan = (char **)realloc(e->an, (size_t)(e->nattr + 1) * sizeof *nan), **nav = (char **)realloc(e->av, (size_t)(e->nattr + 1) * sizeof *nav);
        if (!nan || !nav) { x->bad = true; return e; }
        e->an = nan; e->av = nav; e->an[e->nattr] = an; e->av[e->nattr] = av; e->nattr++;
    }
    parse_content(x, e, depth);
    if (starts(x, "</")) { skip_to(x, ">"); } else x->bad = true;
    return e;
}

DocumentBuilderFactory *DocumentBuilderFactory_newInstance(void) { return (DocumentBuilderFactory *)calloc(1, sizeof(DocumentBuilderFactory)); }
DocumentBuilder *DocumentBuilderFactory_newDocumentBuilder(DocumentBuilderFactory *f) { (void)f; return (DocumentBuilder *)calloc(1, sizeof(DocumentBuilder)); }

Document *DocumentBuilder_parse(DocumentBuilder *b, struct File *file) {
    (void)b;
    const char *path = (const char *)file;                    /* File comeca por char path[] */
    FILE *f = path ? fopen(path, "rb") : NULL;
    if (!f) { J2C_THROW_IF_CAUGHT(J2C_EX_FileNotFoundException, path ? path : "null"); return NULL; }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    char *buf = (char *)malloc((size_t)(sz > 0 ? sz : 0) + 1); if (!buf) { fclose(f); return NULL; }
    size_t rd = fread(buf, 1, (size_t)(sz > 0 ? sz : 0), f); fclose(f); buf[rd] = 0;
    XP x = { buf, buf + rd, false };
    if (rd >= 3 && (unsigned char)buf[0] == 0xEF && (unsigned char)buf[1] == 0xBB && (unsigned char)buf[2] == 0xBF) x.p += 3;    /* BOM */
    Element *doc = enew(1);
    if (doc) {
        for (;;) {
            skip_ws(&x);
            if (x.p >= x.end) break;
            if (starts(&x, "<?")) { x.p += 2; skip_to(&x, "?>"); continue; }
            if (starts(&x, "<!--")) { x.p += 4; skip_to(&x, "-->"); continue; }
            if (starts(&x, "<!")) { skip_to(&x, ">"); continue; }
            Element *r = parse_elem(&x, 0); if (r) eadd(doc, r);
            break;
        }
    }
    free(buf);
    if (!doc || doc->nch == 0 || x.bad) { J2C_THROW_IF_CAUGHT(J2C_EX_IOException, "XML invalido"); if (!doc || doc->nch == 0) return NULL; }
    Document *d = (Document *)calloc(1, sizeof(Document)); if (d) d->root = doc->ch[0];
    return d;
}
Element *Document_getDocumentElement(Document *d) { return d ? d->root : NULL; }
const char *Element_getTagName(Element *e) { return e && e->name ? e->name : ""; }
static int attr_idx(Element *e, const char *n) { if (e && n) for (int32_t i = 0; i < e->nattr; i++) if (!strcmp(e->an[i], n)) return i; return -1; }
const char *Element_getAttribute(Element *e, const char *n) { int i = attr_idx(e, n); return i >= 0 ? e->av[i] : ""; }
bool Element_hasAttribute(Element *e, const char *n) { return attr_idx(e, n) >= 0; }
static void collect(Element *e, const char *name, NodeList *l, int *cap) {
    for (int32_t i = 0; e && i < e->nch; i++) {
        Element *c = e->ch[i];
        if (c->kind != 1) continue;
        if (!name || !strcmp(name, "*") || !strcmp(c->name, name)) {
            if (l->n == *cap) { *cap = *cap ? *cap * 2 : 8; Element **nv = (Element **)realloc(l->v, (size_t)*cap * sizeof *nv); if (!nv) return; l->v = nv; }
            l->v[l->n++] = c;
        }
        collect(c, name, l, cap);
    }
}
NodeList *Element_getElementsByTagName(Element *e, const char *name) {
    NodeList *l = (NodeList *)calloc(1, sizeof(NodeList)); int cap = 0; if (l) collect(e, name, l, &cap); return l;
}
NodeList *Element_getChildNodes(Element *e) {
    NodeList *l = (NodeList *)calloc(1, sizeof(NodeList)); if (!l || !e) return l;
    l->v = e->nch ? (Element **)malloc((size_t)e->nch * sizeof(Element *)) : NULL;
    if (l->v) { memcpy(l->v, e->ch, (size_t)e->nch * sizeof(Element *)); l->n = e->nch; }
    return l;
}
static void text_of(Element *e, char **buf, size_t *len) {
    if (e->kind == 3) { size_t n = strlen(e->text ? e->text : ""); *buf = (char *)realloc(*buf, *len + n + 1); memcpy(*buf + *len, e->text ? e->text : "", n); *len += n; (*buf)[*len] = 0; return; }
    for (int32_t i = 0; i < e->nch; i++) text_of(e->ch[i], buf, len);
}
const char *Element_getTextContent(Element *e) {
    if (!e) return "";
    char *b = (char *)malloc(1); size_t n = 0; b[0] = 0; text_of(e, &b, &n);
    char *r = J2C_stralloc(n + 1); if (r) memcpy(r, b, n + 1); free(b); return r ? r : "";
}
Element *Element_getParentNode(Element *e) { return e ? e->parent : NULL; }
int32_t NodeList_getLength(NodeList *l) { return l ? l->n : 0; }
Element *NodeList_item(NodeList *l, int32_t i) { return (l && i >= 0 && i < l->n) ? l->v[i] : NULL; }
bool Element_isElement(const void *n) { return n && ((const Element *)n)->kind == 1; }
