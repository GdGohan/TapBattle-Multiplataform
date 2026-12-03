#include "j2c_memory.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>

#define J2CMEM_MAGIC 0x4A32434Du
#ifdef TCB_MEMTRACE   /* diagnostico de vazamento: lista de blocos vivos (+8 bytes por bloco) */
typedef union J2CMemHeader { struct { size_t size; uint32_t magic; void *prev, *next; } h; long double align_ld; void *align_ptr; } J2CMemHeader;
static J2CMemHeader *g_live;
static void trace_add(J2CMemHeader *h) { h->h.prev = NULL; h->h.next = g_live; if (g_live) g_live->h.prev = h; g_live = h; }
static void trace_del(J2CMemHeader *h) { if (h->h.prev) ((J2CMemHeader *)h->h.prev)->h.next = h->h.next; else g_live = (J2CMemHeader *)h->h.next; if (h->h.next) ((J2CMemHeader *)h->h.next)->h.prev = h->h.prev; }
#else
typedef union J2CMemHeader { struct { size_t size; uint32_t magic; } h; long double align_ld; void *align_ptr; } J2CMemHeader;
#define trace_add(h) ((void)0)
#define trace_del(h) ((void)0)
#endif
static J2CMemStats g_stats;
#if defined(__GNUC__)
extern void ap_plat_log(int, const char *, const char *) __attribute__((weak));
extern void ap_plat_log_flush(void) __attribute__((weak));
#endif

void *J2C_mem_malloc(size_t n) {
    if (!n) n = 1;
    if (n > SIZE_MAX - sizeof(J2CMemHeader)) { g_stats.failed_allocations++; return NULL; }
    J2CMemHeader *h = (J2CMemHeader *)malloc(sizeof(*h) + n);
    if (!h) { g_stats.failed_allocations++; return NULL; }
    h->h.size = n; h->h.magic = J2CMEM_MAGIC; trace_add(h);
    g_stats.current_bytes += n; g_stats.live_blocks++; g_stats.total_allocations++; g_stats.total_bytes += n;
    if (g_stats.current_bytes > g_stats.peak_bytes) g_stats.peak_bytes = g_stats.current_bytes;
    if (n > g_stats.largest_request) g_stats.largest_request = n;
    return h + 1;
}
void *J2C_mem_calloc(size_t c, size_t n) {
    if (c && n > SIZE_MAX / c) { g_stats.failed_allocations++; return NULL; }
    size_t total = c * n; void *p = J2C_mem_malloc(total);
    if (p) memset(p, 0, total);
    return p;
}
void *J2C_mem_realloc(void *p, size_t n) {
    if (!p) return J2C_mem_malloc(n);
    if (!n) { J2C_mem_free(p); return NULL; }
    J2CMemHeader *old = ((J2CMemHeader *)p) - 1;
    if (old->h.magic != J2CMEM_MAGIC || n > SIZE_MAX - sizeof(*old)) { g_stats.failed_allocations++; return NULL; }
    size_t prior = old->h.size;
    trace_del(old);
    J2CMemHeader *h = (J2CMemHeader *)realloc(old, sizeof(*h) + n);
    if (!h) { g_stats.failed_allocations++; trace_add(old); return NULL; }
    h->h.size = n; h->h.magic = J2CMEM_MAGIC; trace_add(h);
    g_stats.current_bytes = g_stats.current_bytes - prior + n;
    if (g_stats.current_bytes > g_stats.peak_bytes) g_stats.peak_bytes = g_stats.current_bytes;
    if (n > g_stats.largest_request) g_stats.largest_request = n;
    return h + 1;
}
char *J2C_mem_strdup(const char *s) { if (!s) return NULL; size_t n = strlen(s) + 1; char *p = (char *)J2C_mem_malloc(n); if (p) memcpy(p, s, n); return p; }
void J2C_mem_free(void *p) {
    if (!p) return;
    J2CMemHeader *h = ((J2CMemHeader *)p) - 1;
    if (h->h.magic != J2CMEM_MAGIC) return; /* evita corromper heap em ponteiro externo */
    size_t n = h->h.size; h->h.magic = 0; trace_del(h);
    g_stats.current_bytes = g_stats.current_bytes >= n ? g_stats.current_bytes - n : 0;
    if (g_stats.live_blocks) g_stats.live_blocks--;
    g_stats.total_frees++;
    free(h);
}
#ifdef TCB_MEMTRACE
/* Agrupa os blocos vivos por (tamanho, 1o int32 = id de classe J2C) e mostra os que mais cresceram desde a chamada anterior. */
#define MT_N 512
static struct { uint32_t size, cls; unsigned cnt, prev; } mt[MT_N];
void J2C_mem_trace_dump(void) {
    for (int i = 0; i < MT_N; i++) { mt[i].prev = mt[i].cnt; mt[i].cnt = 0; }
    for (J2CMemHeader *h = g_live; h; h = (J2CMemHeader *)h->h.next) {
        uint32_t cls = h->h.size >= 4 ? *(const uint32_t *)(h + 1) : 0, sz = (uint32_t)h->h.size;
        unsigned k = (sz * 2654435761u ^ cls * 40503u) % MT_N;
        for (int probe = 0; probe < MT_N; probe++, k = (k + 1) % MT_N) {
            if (mt[k].cnt == 0 && mt[k].prev == 0) { mt[k].size = sz; mt[k].cls = cls; }
            if (mt[k].size == sz && mt[k].cls == cls) { mt[k].cnt++; break; }
        }
    }
    int top[6] = { -1, -1, -1, -1, -1, -1 }; long dl[6] = { 0 };
    for (int i = 0; i < MT_N; i++) { long d = (long)mt[i].cnt - (long)mt[i].prev; if (d <= 0) continue;
        for (int t = 0; t < 6; t++) if (top[t] < 0 || d > dl[t]) { for (int u = 5; u > t; u--) { top[u] = top[u-1]; dl[u] = dl[u-1]; } top[t] = i; dl[t] = d; break; } }
    char b[400]; int o = snprintf(b, sizeof b, "crescimento:");
    for (int t = 0; t < 6 && top[t] >= 0; t++) o += snprintf(b + o, sizeof b - (size_t)o, " [%uB cls=%u +%ld tot=%u]", mt[top[t]].size, mt[top[t]].cls, dl[t], mt[top[t]].cnt);
    fprintf(stderr, "[J2C-MEM] %s\n", b);
#if defined(__GNUC__)
    if (ap_plat_log && ap_plat_log_flush) { ap_plat_log(6, "J2C-MEM", b); }
#endif
}
#endif
#ifdef TCB_MEMTRACE
/* Os grupos (tamanho, 1o int32) que mais ocupam agora: onde esta o heap. */
void J2C_mem_trace_top(int n) {
    J2C_mem_trace_dump();
    for (int r = 0; r < n; r++) { int b = -1;
        for (int i = 0; i < MT_N; i++) if (mt[i].cnt && (b < 0 || (uint64_t)mt[i].size * mt[i].cnt > (uint64_t)mt[b].size * mt[b].cnt)) b = i;
        if (b < 0) break;
        fprintf(stderr, "[J2C-TOP] %luKB = %u x %uB (1o int32=%u / 0x%08x)\n", (unsigned long)((uint64_t)mt[b].size * mt[b].cnt >> 10), mt[b].cnt, mt[b].size, mt[b].cls, mt[b].cls);
        mt[b].prev = mt[b].cnt; mt[b].cnt = 0; }
}
#endif
void J2C_mem_get_stats(J2CMemStats *out) { if (out) *out = g_stats; }
void J2C_mem_reset_peak(void) { g_stats.peak_bytes = g_stats.current_bytes; g_stats.largest_request = 0; }
void J2C_mem_report(const char *tag) {
    fprintf(stderr, "[J2C-MEM] %s current=%lu peak=%lu blocks=%lu allocs=%lu failed=%lu largest=%lu\n",
        tag ? tag : "snapshot", (unsigned long)g_stats.current_bytes, (unsigned long)g_stats.peak_bytes,
        (unsigned long)g_stats.live_blocks, (unsigned long)g_stats.total_allocations,
        (unsigned long)g_stats.failed_allocations, (unsigned long)g_stats.largest_request);
}

struct J2CMemArenaBlock { struct J2CMemArenaBlock *next; size_t used, capacity; unsigned char data[]; };
bool J2C_arena_init(J2CMemArena *a, size_t block_size) { if (!a) return false; memset(a,0,sizeof(*a)); a->block_size = block_size < 1024 ? 1024 : block_size; return true; }
void *J2C_arena_alloc(J2CMemArena *a, size_t n, size_t align) {
    if (!a || !n) return NULL;
    if (align < sizeof(void *)) align = sizeof(void *);
    /* Alinhamento deve ser potencia de dois. */
    if (align & (align - 1)) return NULL;
    J2CMemArenaBlock *b = a->head;
    size_t off = 0;
    if (b) {
        uintptr_t base = (uintptr_t)b->data;
        uintptr_t cur = base + b->used;
        uintptr_t aligned = (cur + align - 1) & ~(uintptr_t)(align - 1);
        off = (size_t)(aligned - base);
    }
    if (!b || off > b->capacity || n > b->capacity - off) {
        size_t cap = a->block_size;
        if (cap < n + align) cap = n + align;
        b = (J2CMemArenaBlock *)J2C_mem_malloc(sizeof(*b) + cap);
        if (!b) return NULL;
        b->next = a->head; b->used = 0; b->capacity = cap; a->head = b;
        a->bytes_reserved += cap;
        uintptr_t base = (uintptr_t)b->data;
        uintptr_t aligned = (base + align - 1) & ~(uintptr_t)(align - 1);
        off = (size_t)(aligned - base);
    }
    if (off > b->capacity || n > b->capacity - off) return NULL;
    b->used = off + n; a->bytes_used += n;
    return b->data + off;
}
void J2C_arena_reset(J2CMemArena *a) { if (!a) return; J2CMemArenaBlock *b=a->head; if (!b) return; J2CMemArenaBlock *next=b->next; while(next){J2CMemArenaBlock *n=next->next;J2C_mem_free(next);next=n;} b->next=NULL;b->used=0;a->bytes_reserved=b->capacity;a->bytes_used=0; }
void J2C_arena_destroy(J2CMemArena *a) { if (!a) return; J2CMemArenaBlock *b=a->head;while(b){J2CMemArenaBlock*n=b->next;J2C_mem_free(b);b=n;}memset(a,0,sizeof(*a)); }
struct J2CMemPoolNode { struct J2CMemPoolNode *next; };
bool J2C_pool_init(J2CMemPool *p,size_t item,size_t count){if(!p||!item||!count)return false;memset(p,0,sizeof(*p));size_t stride=item<sizeof(J2CMemPoolNode)?sizeof(J2CMemPoolNode):item;if(stride%sizeof(void*))stride+=sizeof(void*)-(stride%sizeof(void*));if(count>SIZE_MAX/stride)return false;p->storage=J2C_mem_malloc(stride*count);if(!p->storage)return false;p->item_size=stride;p->capacity=p->available=count;for(size_t i=0;i<count;i++){J2CMemPoolNode*n=(J2CMemPoolNode*)((char*)p->storage+i*stride);n->next=p->free_list;p->free_list=n;}return true;}
void *J2C_pool_alloc(J2CMemPool*p){if(!p||!p->free_list)return NULL;J2CMemPoolNode*n=p->free_list;p->free_list=n->next;p->available--;return n;}
void J2C_pool_free(J2CMemPool*p,void*x){if(!p||!x||!p->storage)return;uintptr_t q=(uintptr_t)x,b=(uintptr_t)p->storage;size_t bytes=p->item_size*p->capacity;if(q<b||q>=b+bytes||(q-b)%p->item_size)return;J2CMemPoolNode*n=(J2CMemPoolNode*)x;n->next=p->free_list;p->free_list=n;if(p->available<p->capacity)p->available++;}
void J2C_pool_destroy(J2CMemPool*p){if(!p)return;J2C_mem_free(p->storage);memset(p,0,sizeof(*p));}

/* Chamado pelo runtime quando uma alocacao de array falha. */
#if defined(__GNUC__)
extern int64_t ap_plat_free_memory(void) __attribute__((weak));
#else
extern int64_t ap_plat_free_memory(void);
#endif
void ap_oom_report(size_t requested) {
    int64_t free_now = 0;
#if defined(__GNUC__)
    if (ap_plat_free_memory) free_now = ap_plat_free_memory();
#else
    free_now = ap_plat_free_memory();
#endif
    fprintf(stderr, "[J2C-MEM] OOM requested=%lu free=%lld\n", (unsigned long)requested, (long long)free_now);
    J2C_mem_report("out-of-memory");
#if defined(__GNUC__)
    if (ap_plat_log && ap_plat_log_flush) {     /* registra no log.txt do Memory Stick (o stderr nao aparece na PSP) */
        char b[160]; snprintf(b, sizeof b, "OOM pedido=%lu livre=%lld vivo=%lu pico=%lu falhas=%lu", (unsigned long)requested, (long long)free_now,
            (unsigned long)g_stats.current_bytes, (unsigned long)g_stats.peak_bytes, (unsigned long)g_stats.failed_allocations);
        ap_plat_log(6, "J2C-MEM", b); ap_plat_log_flush();
    }
#endif
}
