#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "common/common.h"
#include "common/alloc/allocator.h"
#include "common/alloc/allocator_impl.h"
#include "common/alloc/arena_alloc.h"
#include "common/alloc/arena_alloc_impl.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"

static void* _arena_alloc(Allocator *alloc, size_t size) {
    Arena *a = container_of(alloc, Arena, base);

    size_t real_size = size + ALIGN_SIZE;
    real_size = ALIGN(real_size);

    if (a->offset + real_size > a->size)
        return NULL;

    void *ptr = a->buffer + a->offset;
    a->offset += real_size;

    *((size_t *)ptr) = size;

    return ((char *)ptr) + ALIGN_SIZE;
}

static void* _arena_realloc(Allocator *a, void *ptr, size_t size) {
    // realloc(NULL, size) == malloc(size)
    if (ptr == NULL)
        return _arena_alloc(a, size);
    size_t actual_size = *(size_t *)((char *)ptr - ALIGN_SIZE);
    if (actual_size >= size) {
        *((size_t *)((char *)ptr - ALIGN_SIZE)) = size;
        return ptr;
    }

    void *p = _arena_alloc(a, size);
    if (p == NULL) return NULL;
    
    memcpy(p, ptr, actual_size);
    
    return p;
}

static void _arena_free(Allocator *a, void *ptr) {
    (void)a;
    (void)ptr;
}

static size_t _arena_sizeof(Allocator *a, void *ptr) {
    (void)a;
    return *(size_t *)((char *)ptr - ALIGN_SIZE);
}

AllocVTable arena_alloc_vTable = {
    .alloc = _arena_alloc,
    .realloc = _arena_realloc,
    .free = _arena_free,
    ._sizeof = _arena_sizeof,
};

void _Arena_init(Arena *ctx) {
    Allocator_init(&ctx->base, &arena_alloc_vTable);
}

void arena_reset(Arena *a) {
    a->offset = 0;
}

// Checkpoint / rollback
size_t arena_mark(Arena *a) {
    return a->offset;
}

void arena_rewind(Arena *a, size_t mark) {
    a->offset = mark;
}

#pragma GCC diagnostic pop
