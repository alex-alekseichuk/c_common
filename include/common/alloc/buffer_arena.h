#pragma once
/**
 * Buffer arena: the Arena struct is stored at the beginning of the caller's
 * buffer, so usable capacity is size - ALIGN(sizeof(Arena)) (32 bytes on x86-64),
 * unlike malloc_arena() where the full requested size is usable.
 * make_buffer_arena() returns NULL when size <= ALIGN(sizeof(Arena)).
 * The buffer must outlive the arena; there is no free function for it.
 */

#include <stddef.h>
#include <stdint.h>
#include "common/common.h"
#include "common/alloc/arena_alloc.h"

_BEGIN_EXTERN_C

COMMON_API Arena *make_buffer_arena(uint8_t *buffer, size_t size);

_END_EXTERN_C
