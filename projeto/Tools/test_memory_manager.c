#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "../PORT_C/j2c_runtime.h"

int main(void) {
    J2CMemStats before, after;
    J2C_mem_get_stats(&before);

    J2CList *list = J2CList_new();
    assert(list);
    for (intptr_t i = 0; i < 100; ++i) assert(J2CList_add(list, (void *)(i + 1)));
    assert(J2CList_size(list) == 100);
    assert((intptr_t)J2CList_get(list, 99) == 100);
    J2CList_clear(list);
    J2CList_trim(list);
    assert(list->cap == 0 && list->v == NULL);
    J2CList_destroy(list);

    J2CMap *map = J2CMap_new();
    assert(map);
    for (intptr_t i = 1; i <= 100; ++i) J2CMap_put(map, (void *)(i * 16), (void *)(i + 100));
    for (intptr_t i = 1; i <= 100; ++i) assert((intptr_t)J2CMap_get(map, (void *)(i * 16)) == i + 100);
    J2CMap_destroy(map);

    J2CMemArena arena;
    assert(J2C_arena_init(&arena, 1024));
    void *a = J2C_arena_alloc(&arena, 128, 16);
    void *b = J2C_arena_alloc(&arena, 4096, 16);
    assert(a && b && ((uintptr_t)a % 16) == 0 && ((uintptr_t)b % 16) == 0);
    J2C_arena_reset(&arena);
    assert(arena.bytes_used == 0);
    J2C_arena_destroy(&arena);

    J2CMemPool pool;
    assert(J2C_pool_init(&pool, 24, 4));
    void *items[4];
    for (int i = 0; i < 4; ++i) { items[i] = J2C_pool_alloc(&pool); assert(items[i]); }
    assert(J2C_pool_alloc(&pool) == NULL);
    J2C_pool_free(&pool, items[0]);
    assert(J2C_pool_alloc(&pool) == items[0]);
    J2C_pool_destroy(&pool);

    J2C_mem_get_stats(&after);
    assert(after.total_allocations > before.total_allocations);
    assert(after.peak_bytes >= after.current_bytes);
    return 0;
}
