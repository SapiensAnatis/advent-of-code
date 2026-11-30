#ifndef AOC2025_LIB_ARENA_H
#define AOC2025_LIB_ARENA_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

struct Arena;

/**
 * A block of memory handed out by an arena, carrying the size and alignment it was allocated with
 * so that it can later be passed to arena_realloc_aligned.
 */
struct ArenaSlice {
    void* ptr;
    size_t size;
    size_t align;
};

struct Arena* arena_create(size_t capacity);

struct ArenaSlice arena_alloc_aligned(struct Arena* arena, size_t size, size_t align);

struct ArenaSlice arena_alloc_aligned_zeroed(struct Arena* arena, size_t size, size_t align);

struct ArenaSlice arena_realloc_aligned(struct Arena* arena, struct ArenaSlice old_slice,
                                        size_t new_size);

void arena_reset(struct Arena* arena);

void arena_free(struct Arena* arena);

/**
 * Perform an allocation using an arena.
 * @param a The arena to use.
 * @param T The type to allocate for.
 * @return A pointer to the allocated type.
 */
#define ARENA_ALLOC(a, T) ((T*)arena_alloc_aligned((a), sizeof(T), alignof(T)).ptr)

/**
 * Perform an array allocation using an arena.
 * @param a The arena to use.
 * @param T The type to allocate for.
 * @param n The number of instances of T to allocate space for.
 * @return A pointer to the allocated array.
 */
#define ARENA_ALLOC_N(a, T, n) ((T*)arena_alloc_aligned((a), sizeof(T) * (n), alignof(T)).ptr)

/**
 * Perform a zero-initialised array allocation using an arena, analogous to calloc.
 * @param a The arena to use.
 * @param T The type to allocate for.
 * @param n The number of instances of T to allocate space for.
 * @return A pointer to the allocated array, with all bytes set to zero.
 */
#define ARENA_ALLOC_N_ZEROED(a, T, n)                                                              \
    ((T*)arena_alloc_aligned_zeroed((a), sizeof(T) * (n), alignof(T)).ptr)

#ifdef __cplusplus
}
#endif

#endif // AOC2025_LIB_ARENA_H
