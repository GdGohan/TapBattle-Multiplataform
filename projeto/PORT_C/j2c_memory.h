#ifndef J2C_MEMORY_H
#define J2C_MEMORY_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct J2CMemStats {
    size_t current_bytes, peak_bytes, total_allocations, failed_allocations;
    size_t live_blocks, largest_request;
    size_t total_frees, total_bytes;   /* acumulados: o profiler usa a diferenca por quadro */
} J2CMemStats;

typedef struct J2CMemArenaBlock J2CMemArenaBlock;
typedef struct J2CMemArena { J2CMemArenaBlock *head; size_t block_size, bytes_reserved, bytes_used; } J2CMemArena;

typedef struct J2CMemPoolNode J2CMemPoolNode;
typedef struct J2CMemPool { void *storage; J2CMemPoolNode *free_list; size_t item_size, capacity, available; } J2CMemPool;

void *J2C_mem_malloc(size_t size);
void *J2C_mem_calloc(size_t count, size_t size);
void *J2C_mem_realloc(void *ptr, size_t size);
char *J2C_mem_strdup(const char *s);
void J2C_mem_free(void *ptr);
void J2C_mem_get_stats(J2CMemStats *out);
void J2C_mem_reset_peak(void);
void J2C_mem_report(const char *tag);

bool J2C_arena_init(J2CMemArena *arena, size_t block_size);
void *J2C_arena_alloc(J2CMemArena *arena, size_t size, size_t alignment);
void J2C_arena_reset(J2CMemArena *arena);
void J2C_arena_destroy(J2CMemArena *arena);

bool J2C_pool_init(J2CMemPool *pool, size_t item_size, size_t capacity);
void *J2C_pool_alloc(J2CMemPool *pool);
void J2C_pool_free(J2CMemPool *pool, void *item);
void J2C_pool_destroy(J2CMemPool *pool);

#endif
