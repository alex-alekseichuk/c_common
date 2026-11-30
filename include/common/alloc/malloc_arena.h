#pragma once
/**
 * Arena allocator allocates memory in a pre-allocated buffer.
 * It can be instantiated dynamically in runtime by make_arena_allocator(),
 * or statically in compile time: define by STATIC_ARENA macro, then init by static_arena_allocator().
 *
 * It's useful for allocating many small objects, as it reduces the number of system calls.
 * Also, it can be used to allocate memory in a fixed-size buffer, which is useful for embedded systems.
 */

#include <stddef.h>
#include "common/common.h"
#include "common/alloc/arena_alloc.h"

_BEGIN_EXTERN_C

COMMON_API Arena *malloc_arena(size_t size);
COMMON_API void free_arena(Arena *a);

_END_EXTERN_C
