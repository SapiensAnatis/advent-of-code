//
// Created by jay on 09/03/2026.
//

#ifndef AOC2025_LIB_HASH_SET_H
#define AOC2025_LIB_HASH_SET_H

#include "lib/arena.h"
#include "lib/hash_fns.h"
#include "lib/hash_map.h"
#include "lib/ptr_cast.h"

/*
 * A hash set is essentially just wrapper over a hash map, where we re-use the hashing properties
 * applied to hash map keys to store hash set values, but store dummy data in the hash map values.
 */

struct HashSet {
    struct HashMap hash_map;
};

struct HashSetIterator {
    const struct HashMap* hash_map;
    struct HashMapIterator hash_map_iterator;
    void* current_value;
};

struct HashSet hash_set_create(size_t value_size, HashFn hash_fn, EqualFn equal_fn,
                               struct Arena* arena);

bool hash_set_contains(const struct HashSet* hash_set, const void* value);

bool hash_set_try_add(struct HashSet* hash_set, const void* value);

void hash_set_ensure_capacity(struct HashSet* hash_set, size_t capacity);

size_t hash_set_size(const struct HashSet* hash_set);

bool hash_set_try_remove(struct HashSet* hash_set, const void* value);

struct HashSetIterator hash_set_iterator_create(const struct HashSet* hash_set);

bool hash_set_iterator_move_next(struct HashSetIterator* iter);

/**
 * Declare a type-safe wrapper around struct HashSet holding values of type T.
 * Generates struct NameHashSet, struct NameHashSetIterator and Name_hash_set_* functions mirroring
 * the hash_set_* API.
 * @param Name Prefix for the generated identifiers (must be a single token).
 * @param T The value type.
 * @param hash_fn The HashFn to hash values with. Must interpret its argument as a T.
 * @param equal_fn The EqualFn to compare values with. Must interpret its arguments as T.
 * @note The set's address must stay stable while an iterator over it is in use.
 */
#define DECLARE_HASH_SET(Name, T, hash_fn, equal_fn)                                               \
    struct Name##HashSet {                                                                         \
        struct HashSet inner;                                                                      \
    };                                                                                             \
                                                                                                   \
    struct Name##HashSetIterator {                                                                 \
        struct HashSetIterator inner;                                                              \
        const T* current_value;                                                                    \
    };                                                                                             \
                                                                                                   \
    [[maybe_unused]] static inline struct Name##HashSet Name##_hash_set_create(                    \
        struct Arena* arena) {                                                                     \
        const struct Name##HashSet result = {                                                      \
            .inner = hash_set_create(sizeof(T), (hash_fn), (equal_fn), arena)};                    \
        return result;                                                                             \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline bool Name##_hash_set_contains(                                  \
        const struct Name##HashSet* hash_set, const T* value) {                                    \
        return hash_set_contains(&hash_set->inner, value);                                         \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline bool Name##_hash_set_try_add(struct Name##HashSet* hash_set,    \
                                                                const T* value) {                  \
        return hash_set_try_add(&hash_set->inner, value);                                          \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_hash_set_ensure_capacity(                           \
        struct Name##HashSet* hash_set, size_t capacity) {                                         \
        hash_set_ensure_capacity(&hash_set->inner, capacity);                                      \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline size_t Name##_hash_set_size(                                    \
        const struct Name##HashSet* hash_set) {                                                    \
        return hash_set_size(&hash_set->inner);                                                    \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline bool Name##_hash_set_try_remove(struct Name##HashSet* hash_set, \
                                                                   const T* value) {               \
        return hash_set_try_remove(&hash_set->inner, value);                                       \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline struct Name##HashSetIterator Name##_hash_set_iterator_create(   \
        const struct Name##HashSet* hash_set) {                                                    \
        const struct HashSetIterator inner = hash_set_iterator_create(&hash_set->inner);           \
        const struct Name##HashSetIterator result = {                                              \
            .inner = inner,                                                                        \
            .current_value = AOC_PTR_CAST(const T*, inner.current_value),                          \
        };                                                                                         \
        return result;                                                                             \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline bool Name##_hash_set_iterator_move_next(                        \
        struct Name##HashSetIterator* iter) {                                                      \
        if (!hash_set_iterator_move_next(&iter->inner)) {                                          \
            return false;                                                                          \
        }                                                                                          \
        iter->current_value = AOC_PTR_CAST(const T*, iter->inner.current_value);                   \
        return true;                                                                               \
    }

#endif // AOC2025_LIB_HASH_SET_H
