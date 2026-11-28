#include "lib/arena.h"

#include "lib/fatal_error.h"
#include "lib/debug.h"

#include <assert.h>
#include <stdlib.h>

struct Arena {
    void* buffer;
    size_t capacity;
    size_t offset;
};

/**
 * @brief Creates a new Arena.
 * @param capacity The desired maximum capacity of the arena. Allocations that attempt to use more
 * memory than this will fail.
 * @return A pointer to the created arena. This will never be null, as the program will terminate if
 * allocation fails. The returned pointer must later be passed to arena_destroy.
 */
struct Arena* arena_create(size_t capacity) {
    struct Arena* arena = malloc(sizeof(struct Arena));
    if (!arena) {
        // Don't make it the caller's problem by returning null - this is AoC, not a robust
        // high-traffic service, as such there is no scenario where we want to 'handle' allocation
        // failures by doing something different
        // Also on modern Linux this practically never happens anyway
        FATAL_ERROR("failed to allocate arena");
    }

    arena->buffer = malloc(capacity);
    if (!arena->buffer) {
        FATAL_ERROR("failed to allocate arena buffer");
    }

    arena->capacity = capacity;
    arena->offset = 0;

    return arena;
}

/**
 * @brief Allocates a new segment from the arena with the specified size and alignment.
 * @param arena The arena to use.
 * @param size The amount to allocate.
 * @param align The desired alignment of the allocated buffer.
 * @return A pointer to a buffer that is sized and aligned according to the arguments.
 */
void* arena_alloc_aligned(struct Arena* arena, size_t size, size_t align) {
    assert(arena != nullptr);

    bool is_align_power_of_two = align > 0 && ((align & (align - 1)) == 0);
    if (!is_align_power_of_two) {
        // This would make our bit manipulation below fail
        FATAL_ERROR("attempted to allocate with non-power-of-two alignment");
    }

    // Get a value that is aligned correctly but probably overshoots, e.g.
    // offset=0, align=8 -> 7
    // offset=1, align=8 -> 8
    // offset=7, align=8 -> 14
    size_t alloc_start = arena->offset + align - 1;

    if (alloc_start < arena->offset) {
        FATAL_ERROR("arena failed to allocate: offset overflow detected");
    }

    // Round down that offset to the actual allocation boundary
    // offset=0, align=8 -> 7  -> 0111 & ~0111 -> 0
    // offset=1, align=8 -> 8  -> 1000 & ~0111 -> 8
    // offset=7, align=8 -> 14 -> 1110 & ~0111 -> 8
    alloc_start = alloc_start & ~(align - 1);

    assert(alloc_start % align == 0);

    size_t new_arena_offset = alloc_start + size;

    if (new_arena_offset < arena->offset) {
        FATAL_ERROR("arena failed to allocate: offset overflow detected");
    }

    if (new_arena_offset > arena->capacity) {
        FATAL_ERROR("arena failed to allocate: capacity reached");
    }

    DEBUG_PRINT("Handing out memory of size %zu and alignment %zu at offset %zu", size, align, alloc_start);
    DEBUG_PRINT("Current arena offset: %zu / %zu", new_arena_offset, arena->capacity);

    arena->offset = new_arena_offset;
    return (char*)arena->buffer + alloc_start;
}

/**
 * @brief Resets an arena's used capacity, invalidating all pointers belonging to it,
 * but allowing future allocations to use the full capacity.
 * @param arena The arena to reset.
 */
void arena_reset(struct Arena* arena) {
    assert(arena != nullptr);
    arena->offset = 0;
}

/**
 * @brief Destroys an arena, invalidating all pointers belonging to it, as well as the arena itself.
 * @param arena The arena to destroy.
 */
void arena_free(struct Arena* arena) {
    assert(arena != nullptr);

    arena->capacity = 0;
    arena->offset = 0;

    free(arena->buffer);
    arena->buffer = nullptr;

    free(arena);
}
