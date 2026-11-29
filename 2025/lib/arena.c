#include "lib/arena.h"

#include "lib/debug.h"
#include "lib/fatal_error.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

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
 * allocation fails. The returned pointer must later be passed to arena_free.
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
 * @return A slice whose buffer is sized and aligned according to the arguments.
 */
struct ArenaSlice arena_alloc_aligned(struct Arena* arena, size_t size, size_t align) {
    assert(arena != nullptr);
    
    assert(size > 0);
    
    assert(align > 0);
    assert(align <= alignof(max_align_t) && "cannot arena allocate at alignment greater than underlying malloc");

    bool is_align_power_of_two = align > 0 && ((align & (align - 1)) == 0);
    assert(is_align_power_of_two); // Required for bit manipulation ~(align - 1)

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

    DEBUG_PRINT("Handing out memory of size %zu and alignment %zu at offset %zu", size, align,
                alloc_start);
    DEBUG_PRINT("Current arena offset: %zu / %zu", new_arena_offset, arena->capacity);

    arena->offset = new_arena_offset;

    const struct ArenaSlice result = {
        .ptr = (char*)arena->buffer + alloc_start,
        .size = size,
        .align = align,
    };
    return result;
}

/**
 * @brief Allocates a new zero-initialised segment from the arena with the specified size and
 * alignment.
 * @param arena The arena to use.
 * @param size The amount to allocate.
 * @param align The desired alignment of the allocated buffer.
 * @return A slice whose buffer is sized and aligned according to the arguments, with all bytes set
 * to zero.
 */
struct ArenaSlice arena_alloc_aligned_zeroed(struct Arena* arena, size_t size, size_t align) {
    const struct ArenaSlice slice = arena_alloc_aligned(arena, size, align);
    memset(slice.ptr, 0, slice.size);
    return slice;
}

/**
 * @brief Checks whether a slice lies entirely within the part of the arena that has been handed
 * out, and is aligned as it claims to be.
 * @param arena The arena that the slice supposedly came from.
 * @param slice The slice to check.
 * @return True if the slice could have been allocated from this arena, false otherwise.
 * @note This can't prove the slice is genuine, e.g. a slice with a forged size that still fits
 * inside the arena will pass.
 */
[[maybe_unused]] static bool arena_contains_slice(const struct Arena* arena,
                                                  const struct ArenaSlice slice) {
    // Compare as integers: relational comparison of pointers into different objects is UB
    const uintptr_t used_start = (uintptr_t)arena->buffer;
    const uintptr_t used_end = used_start + arena->offset;
    const uintptr_t slice_start = (uintptr_t)slice.ptr;

    if (slice_start < used_start || slice_start > used_end) {
        return false;
    }

    // Written as a subtraction so that a huge slice.size can't overflow the check
    if (slice.size > used_end - slice_start) {
        return false;
    }

    return slice.align > 0 && slice_start % slice.align == 0;
}

/**
 * @brief Resizes a segment previously allocated from the arena, preserving its contents.
 * If the segment is the most recent allocation from the arena, it is resized in place. Otherwise,
 * a new segment is allocated and the contents are copied into it, and the old segment's memory is
 * not reclaimed until the arena is reset.
 * @param arena The arena that the segment was allocated from.
 * @param old_slice The slice to resize, as returned by arena_alloc_aligned or
 * arena_realloc_aligned. It must not be used after this call.
 * @param new_size The desired size of the segment.
 * @return A slice with a size of _at least_ new_size, with the same alignment as old_slice. Its
 * pointer may or may not equal old_slice's pointer.
 */
struct ArenaSlice arena_realloc_aligned(struct Arena* arena, struct ArenaSlice old_slice,
                                        size_t new_size) {
    assert(arena != nullptr);
    assert(old_slice.ptr != nullptr);
    assert(arena_contains_slice(arena, old_slice) &&
           "old_slice does not appear to belong to provided arena");
    assert(new_size > 0);

    if (old_slice.size >= new_size) {
        // Do nothing and just waste some arena space for the sake of laziness
        // We need to special-case this to avoid memcpy at the end writing outside of the bounds of
        // a new smaller slice
        return old_slice;
    }
    const size_t old_slice_offset = (char*)old_slice.ptr - (char*)arena->buffer;
    const bool was_last_slice = (old_slice_offset + old_slice.size) == arena->offset;

    if (was_last_slice) {
        // Fast path: no new allocations have happened since we handed out that slice
        DEBUG_PRINT("Fast path realloc possible: growing size from %zu to %zu", old_slice.size,
                    new_size);

        const size_t slice_start = arena->offset - old_slice.size;
        const size_t new_arena_offset = slice_start + new_size;

        if (new_arena_offset < slice_start) {
            FATAL_ERROR("arena failed to allocate: offset overflow detected");
        }

        if (new_arena_offset > arena->capacity) {
            FATAL_ERROR("arena failed to allocate: capacity reached");
        }

        arena->offset = new_arena_offset;

        const struct ArenaSlice result = {
            .ptr = old_slice.ptr,
            .size = new_size,
            .align = old_slice.align,
        };
        return result;
    }

    struct ArenaSlice res = arena_alloc_aligned(arena, new_size, old_slice.align);
    memcpy(res.ptr, old_slice.ptr, old_slice.size);
    return res;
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
