/* j2c_strings.c - memoria das Strings temporarias do codigo traduzido (ver j2c_runtime.h).
 *
 * Thread principal: arena em blocos de 64 KB, liberada inteira em J2C_str_frame_end() (fim do quadro);
 * fica so o primeiro bloco. Outras threads (carregamento, rede, vozes): heap (o Java tinha GC; aqui essas
 * strings vazam, mas essas threads concatenam pouco).
 * J2C_strkeep: o tradutor chama ao guardar uma String em campo/static/array/colecao.
 */
#include "j2c_all.h"

#define ARENA_CHUNK (64 * 1024)
typedef struct Chunk { struct Chunk *next; size_t used, cap; char data[]; } Chunk;
static Chunk *g_head;                 /* bloco atual (o primeiro da lista e o mais novo) */
static uintptr_t g_main_tid; static bool g_main_set;
static size_t g_peak, g_now;

void J2C_str_set_main_thread(void) { g_main_tid = ap_plat_thread_id(); g_main_set = true; }

static bool on_main(void) {
    if (!g_main_set) J2C_str_set_main_thread();      /* o primeiro a usar (j2c_clinit_all) e o principal */
    return ap_plat_thread_id() == g_main_tid;
}

static Chunk *new_chunk(size_t need) {
    size_t cap = need > ARENA_CHUNK ? need : ARENA_CHUNK;
    Chunk *c = (Chunk *)malloc(sizeof(Chunk) + cap);
    if (!c) { extern void ap_oom_report(size_t); ap_oom_report(sizeof(Chunk) + cap); return NULL; }
    c->used = 0; c->cap = cap; c->next = g_head; g_head = c;
    return c;
}

char *J2C_stralloc(size_t n) {
    if (n == 0) n = 1;
    if (!on_main()) {
        char *p = (char *)J2C_mem_calloc(1, n);
        if (!p) { static char empty[1]; return empty; }
        return p;
    }
    n = (n + 7) & ~(size_t)7;
    Chunk *c = g_head;
    if (!c || c->used + n > c->cap) c = new_chunk(n);
    if (!c) { static char empty[8]; return empty; }
    char *p = c->data + c->used; c->used += n;
    g_now += n; if (g_now > g_peak) g_peak = g_now;
    return p;
}

bool J2C_str_in_arena(const void *p) {
    const char *q = (const char *)p;
    for (Chunk *c = g_head; c; c = c->next) if (q >= c->data && q < c->data + c->cap) return true;
    return false;
}

const char *J2C_strkeep(const char *s) {
    if (!s || !J2C_str_in_arena(s)) return s;       /* literal, heap ou NULL: ja dura */
    return J2C_mem_strdup(s);
}

void J2C_str_frame_end(void) {
    if (!on_main() || !g_head) return;
    /* fica so o bloco mais antigo (fim da lista), zerado */
    Chunk *keep = g_head;
    while (keep->next) keep = keep->next;
    for (Chunk *c = g_head; c && c != keep; ) { Chunk *n = c->next; free(c); c = n; }
    keep->used = 0; g_head = keep; g_now = 0;
}

size_t J2C_str_peak(void) { return g_peak; }
