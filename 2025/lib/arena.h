#ifndef AOC2025_LIB_ARENA_H
#define AOC2025_LIB_ARENA_H

#include <stddef.h>

struct Arena;

struct Arena* arena_create(size_t capacity);

void* arena_alloc_aligned(struct Arena* arena, size_t amount, size_t align);

void arena_reset(struct Arena* arena);

void arena_free(struct Arena* arena);

/**
 * Perform an allocation using an arena.
 * @param a The arena to use.
 * @param T The type to allocate for.
 * @return A pointer to the allocated type.
 */
#define ARENA_ALLOC(a, T) ((T*)arena_alloc_aligned((a), sizeof(T), alignof(T)))

/**
 * Perform an array allocation using an arena.
 * @param a The arena to use.
 * @param T The type to allocate for.
 * @param n The number of instances of T to allocate space for.
 * @return A pointer to the allocated array.
 */
#define ARENA_ALLOC_N(a, T, n) ((T*)arena_alloc_aligned((a), sizeof(T) * (n), alignof(T)))

#endif // AOC2025_LIB_ARENA_H
