#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "common/common.h"
#include "common/alloc/allocator.h"
#include "common/alloc/allocator_impl.h"
#include "common/alloc/arena_alloc.h"
#include "common/alloc/arena_alloc_impl.h"
#include "common/alloc/buffer_arena.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"

Arena *make_buffer_arena(uint8_t *buffer, size_t size) {
    size_t n = ALIGN(sizeof(Arena));
    if (n >= size) return NULL;

    Arena *a = (void *)buffer;

    a->buffer = buffer + n;
    a->size = size - n;
    a->offset = 0;

    _Arena_init(a);
    return a;
}

#pragma GCC diagnostic pop
