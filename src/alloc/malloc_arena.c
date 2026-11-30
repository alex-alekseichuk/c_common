#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "common/common.h"
#include "common/alloc/allocator.h"
#include "common/alloc/allocator_impl.h"
#include "common/alloc/arena_alloc.h"
#include "common/alloc/arena_alloc_impl.h"
#include "common/alloc/malloc_arena.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"

Arena *malloc_arena(size_t size) {
    Arena *a = malloc(sizeof(Arena));
    if (!a) return NULL;

    a->buffer = malloc(size);
    if (!a->buffer) {
        free(a);
        return NULL;
    }

    a->size = size;
    a->offset = 0;

    _Arena_init(a);
    return a;
}

void free_arena(Arena *a) {
    free(a->buffer);
    free(a);
}


#pragma GCC diagnostic pop
