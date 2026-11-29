#ifndef AOC2025_LIB_VECTOR_H
#define AOC2025_LIB_VECTOR_H

#include "lib/arena.h"
#include "lib/ptr_cast.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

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
 * Declare a type-safe wrapper around struct Vector for elements of type T.
 * Generates struct NameVector and Name_vector_* functions mirroring the vector_* API.
 * @param Name Prefix for the generated identifiers (must be a single token).
 * @param T The element type (may be multiple tokens, e.g. struct Range).
 */
#define DECLARE_VECTOR(Name, T)                                                                    \
    typedef T Name##VectorElement;                                                                 \
                                                                                                   \
    struct Name##Vector {                                                                          \
        struct Vector* inner;                                                                      \
    };                                                                                             \
                                                                                                   \
    /* Intended to be created via DEFINE_VECTOR_COMPARATOR, which checks the comparator */         \
    /* against T. Not enforced: C can't stop one being built by hand. */                           \
    struct Name##VectorComparator {                                                                \
        int (*untyped)(const void*, const void*);                                                  \
    };                                                                                             \
                                                                                                   \
    [[maybe_unused]] static inline struct Name##Vector Name##_vector_create(struct Arena* arena) { \
        const struct Name##Vector result = {.inner = vector_create(sizeof(T), arena)};             \
        return result;                                                                             \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline T* Name##_vector_at(struct Name##Vector vector, size_t index) { \
        return AOC_PTR_CAST(T*, vector_at(vector.inner, index));                                   \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_vector_append(struct Name##Vector vector,           \
                                                             const T* element) {                   \
        vector_append(vector.inner, element);                                                      \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_vector_append_range(                                \
        struct Name##Vector vector, const T* elements, size_t elements_size) {                     \
        vector_append_range(vector.inner, elements, elements_size);                                \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline size_t Name##_vector_size(struct Name##Vector vector) {         \
        return vector_size(vector.inner);                                                          \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline T* Name##_vector_data(struct Name##Vector vector) {             \
        return AOC_PTR_CAST(T*, vector_data(vector.inner));                                        \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_vector_pop(struct Name##Vector vector,              \
                                                          T* out_value) {                          \
        vector_pop(vector.inner, out_value);                                                       \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline T* Name##_vector_front(struct Name##Vector vector) {            \
        return AOC_PTR_CAST(T*, vector_front(vector.inner));                                       \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline T* Name##_vector_back(struct Name##Vector vector) {             \
        return AOC_PTR_CAST(T*, vector_back(vector.inner));                                        \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_vector_remove_at(struct Name##Vector vector,        \
                                                                size_t index) {                    \
        vector_remove_at(vector.inner, index);                                                     \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_vector_sort(                                        \
        struct Name##Vector vector, struct Name##VectorComparator comparer) {                      \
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
        return fn(AOC_PTR_CAST(const Name##VectorElement*, a),                                     \
                  AOC_PTR_CAST(const Name##VectorElement*, b));                                    \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static const struct Name##VectorComparator fn##_comparator = {fn##_untyped};

// Vectors of primitive types. Vectors of structs are declared alongside the struct definition.
DECLARE_VECTOR(Char, char)
DECLARE_VECTOR(Int32, int32_t)
DECLARE_VECTOR(Int64, int64_t)
DECLARE_VECTOR(Size, size_t)

#endif // AOC2025_LIB_VECTOR_H
