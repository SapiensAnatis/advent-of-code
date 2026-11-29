#include "lib/vector.h"

#include "lib/arena.h"
#include "lib/debug.h"
#include "lib/fatal_error.h"

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct Vector {
    struct ArenaSlice data_slice;
    size_t size;
    size_t element_size;
    struct Arena* arena;
};

static constexpr size_t VECTOR_INITIAL_CAPACITY = 4;

static size_t vector_capacity(const struct Vector* vector) {
    return vector->data_slice.size / vector->element_size;
}

/**
 * Creates a new vector.
 * @param element_size The size of each individual element.
 * @param arena The arena to use for allocation.
 * @return A pointer to the created vector.
 */
struct Vector* vector_create(const size_t element_size, struct Arena* arena) {
    // DEBUG_PRINT("Creating new vector with element_size %ld", element_size);

    struct Vector* result = ARENA_ALLOC(arena, struct Vector);

    // Can't use arena alloc macros as requested alignment is unknown here
    struct ArenaSlice slice =
        arena_alloc_aligned(arena, element_size * VECTOR_INITIAL_CAPACITY, alignof(max_align_t));

    result->data_slice = slice;
    result->size = 0;
    result->element_size = element_size;
    result->arena = arena;

    return result;
}

void* vector_at(const struct Vector* vector, const size_t index) {
    if (index >= vector->size) {
        assert(false && "out of bounds access to vector");
        abort();
    }

    void* element_ptr = ((char*)vector->data_slice.ptr) + (index * vector->element_size);

    return element_ptr;
}

void vector_append(struct Vector* vector, const void* element) {
    vector_append_range(vector, element, 1);
}

void vector_append_range(struct Vector* vector, const void* elements, const size_t elements_size) {
    // DEBUG_PRINT("Appending elements to vector at %p: %p -> +%ld", (void*)vector, elements,
    //             elements_size);

    size_t required_capacity = vector->size + elements_size;

    if (required_capacity > vector_capacity(vector)) {
        size_t new_capacity = vector_capacity(vector);
        while (new_capacity < required_capacity) {
            new_capacity *= 2;
        }

        DEBUG_PRINT("Expanding vector at %p: from %zu to %zu", (void*)vector,
                    vector_capacity(vector), new_capacity);

        struct ArenaSlice new_slice = arena_realloc_aligned(vector->arena, vector->data_slice,
                                                            new_capacity * vector->element_size);

        vector->data_slice = new_slice;
    }

    void* dest = ((char*)vector->data_slice.ptr) + (vector->size * vector->element_size);

    memcpy(dest, elements, elements_size * vector->element_size);
    vector->size += elements_size;
}

size_t vector_size(const struct Vector* vector) { return vector->size; }

void* vector_data(struct Vector* vector) { return vector->data_slice.ptr; }

/**
 * Remove an element from the end of the vector.
 * @param vector The vector to remove from.
 * @param out_value The value to write to. Can be nullptr if you don't care what value was popped.
 * @return A reference to the removed element.
 */
void vector_pop(struct Vector* vector, void* out_value) {
    if (vector->size == 0) {
        FATAL_ERROR("Attempted to pop from empty vector");
    }

    void* element = vector_at(vector, vector->size - 1);
    vector->size -= 1;

    if (out_value != nullptr) {
        memcpy(out_value, element, vector->element_size);
    }

    // Do NOT do this as we no longer own the value
    // if (vector->deleter) {
    //     (*vector->deleter)(element);
    // }
}

void* vector_front(struct Vector* vector) { return vector_at(vector, 0); }

void* vector_back(struct Vector* vector) { return vector_at(vector, vector->size - 1); }

void vector_remove_at(struct Vector* vector, const size_t index) {
    if (index >= vector->size) {
        FATAL_ERROR("out of bounds access to vector");
    }

    const size_t num_elements_to_move = vector->size - index - 1;

    if (num_elements_to_move > 0) {
        memmove(vector_at(vector, index), vector_at(vector, index + 1),
                num_elements_to_move * vector->element_size);
    }

    vector->size -= 1;
}

void vector_sort(struct Vector* vector, int (*comparer)(const void*, const void*)) {
    qsort(vector->data_slice.ptr, vector->size, vector->element_size, comparer);
}
