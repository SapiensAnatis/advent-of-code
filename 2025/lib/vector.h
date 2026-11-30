#ifndef AOC2025_LIB_VECTOR_H
#define AOC2025_LIB_VECTOR_H

#include "lib/arena.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

struct Vector;

struct Vector* vector_create(size_t element_size, struct Arena* arena);

void* vector_at(const struct Vector* vector, size_t index);

void vector_append(struct Vector* vector, const void* element);

void vector_append_range(struct Vector* vector, const void* elements, size_t elements_size);

size_t vector_size(const struct Vector* vector);

void* vector_data(struct Vector* vector);

void vector_pop(struct Vector* vector, void* out_value);

void* vector_front(struct Vector* vector);

void* vector_back(struct Vector* vector);

void vector_remove_at(struct Vector* vector, size_t index);

void vector_sort(struct Vector* vector, int (*comparer)(const void*, const void*));

/**
 * @brief Names the vector type declared by DECLARE_VECTOR(Name, T).
 * @param Name Prefix for generated identifier (must be a single token).
 *
 * This could have been an inline definition and thus be used before DECLARE_VECTOR,
 * as of C23, but C++ doesn't support that when this header gets included from there.
 */
#define Vector(Name) struct Name##Vector

/**
 * Declare a type-safe wrapper around struct Vector for elements of type T.
 * Generates struct NameVector and Name_vector_* functions mirroring the vector_* API.
 * @param Name Prefix for the generated identifiers (must be a single token).
 * @param T The element type (may be multiple tokens, e.g. struct Range).
 */
#define DECLARE_VECTOR(Name, T)                                                                    \
    typedef T Name##VectorElement;                                                                 \
    struct Name##Vector {                                                                          \
        struct Vector* inner;                                                                      \
    };                                                                                             \
    struct Name##VectorComparator {                                                                \
        int (*untyped)(const void*, const void*);                                                  \
    };                                                                                             \
                                                                                                   \
    [[maybe_unused]] static inline Vector(Name) Name##_vector_create(struct Arena* arena) {        \
        const Vector(Name) result = {.inner = vector_create(sizeof(T), arena)};                    \
        return result;                                                                             \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline T* Name##_vector_at(Vector(Name) vector, size_t index) {        \
        return (T*)vector_at(vector.inner, index);                                                 \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_vector_append(Vector(Name) vector,                  \
                                                             const T* element) {                   \
        vector_append(vector.inner, element);                                                      \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_vector_append_range(                                \
        Vector(Name) vector, const T* elements, size_t elements_size) {                            \
        vector_append_range(vector.inner, elements, elements_size);                                \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline size_t Name##_vector_size(Vector(Name) vector) {                \
        return vector_size(vector.inner);                                                          \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline T* Name##_vector_data(Vector(Name) vector) {                    \
        return (T*)vector_data(vector.inner);                                                      \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_vector_pop(Vector(Name) vector, T* out_value) {     \
        vector_pop(vector.inner, out_value);                                                       \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline T* Name##_vector_front(Vector(Name) vector) {                   \
        return (T*)vector_front(vector.inner);                                                     \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline T* Name##_vector_back(Vector(Name) vector) {                    \
        return (T*)vector_back(vector.inner);                                                      \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_vector_remove_at(Vector(Name) vector,               \
                                                                size_t index) {                    \
        vector_remove_at(vector.inner, index);                                                     \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_vector_sort(                                        \
        Vector(Name) vector, struct Name##VectorComparator comparer) {                             \
        vector_sort(vector.inner, comparer.untyped);                                               \
    }

/**
 * Define a comparator usable with Name_vector_sort, from a type-safe comparison function.
 * Generates fn_comparator, to be passed to Name_vector_sort.
 * @param Name The Name previously given to DECLARE_VECTOR.
 * @param fn A function of type int (*)(const T*, const T*), returning <0, 0 or >0 like qsort.
 */
#define DEFINE_VECTOR_COMPARATOR(Name, fn)                                                         \
    [[maybe_unused]] static int fn##_untyped(const void* a, const void* b) {                       \
        return fn((const Name##VectorElement*)a, (const Name##VectorElement*)b);                   \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static const struct Name##VectorComparator fn##_comparator = {fn##_untyped};

// Vectors of primitive types. Vectors of structs are declared alongside the struct definition.
DECLARE_VECTOR(char, char)
DECLARE_VECTOR(int32, int32_t)
DECLARE_VECTOR(int64, int64_t)
DECLARE_VECTOR(size, size_t)

#ifdef __cplusplus
}
#endif

#endif // AOC2025_LIB_VECTOR_H
