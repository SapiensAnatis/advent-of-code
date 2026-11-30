//
// Created by jay on 09/03/2026.
//

#ifndef AOC2025_LIB_HASH_MAP_H
#define AOC2025_LIB_HASH_MAP_H

#include "lib/arena.h"
#include "lib/hash_fns.h"
#include "lib/vector.h"

#ifdef __cplusplus
extern "C" {
#endif

struct HashMapEntry {
    void* key;
    void* value;
};

DECLARE_VECTOR(HashMapEntry, struct HashMapEntry)

struct HashMapBucket {
    struct HashMapEntryVector entries; // entries.inner is nullptr until first insert
};

struct HashMap {
    struct HashMapBucket* buckets;
    size_t buckets_len;
    size_t total_values_count;
    const size_t key_size;
    const size_t value_size;
    const HashFn hash_fn;
    const EqualFn equal_fn;
    struct Arena* arena;
};

struct HashMapIterator {
    const struct HashMap* hash_map;
    size_t bucket_idx;
    size_t bucket_entry_idx;
    void* current_key;
    void* current_value;
};

struct HashMap hash_map_create(size_t key_size, size_t value_size, HashFn hash_fn, EqualFn equal_fn,
                               struct Arena* arena);

bool hash_map_try_get(const struct HashMap* hash_map, const void* key, void* out_value);

void* hash_map_get_value_ptr(struct HashMap* hash_map, const void* key);

void* hash_map_get_value_ptr_or_add_default(struct HashMap* hash_map, const void* key);

bool hash_map_contains_key(const struct HashMap* hash_map, const void* key);

bool hash_map_try_add(struct HashMap* hash_map, const void* key, const void* value);

void hash_map_ensure_capacity(struct HashMap* hash_map, size_t capacity);

size_t hash_map_size(const struct HashMap* hash_map);

bool hash_map_try_remove(struct HashMap* hash_map, const void* key);

struct HashMapIterator hash_map_iterator_create(const struct HashMap* hash_map);

bool hash_map_iterator_move_next(struct HashMapIterator* iter);

/**
 * Declare a type-safe wrapper around struct HashMap mapping keys of type K to values of type V.
 * Generates struct NameHashMap, struct NameHashMapIterator and Name_hash_map_* functions mirroring
 * the hash_map_* API.
 * @param Name Prefix for the generated identifiers (must be a single token).
 * @param K The key type.
 * @param V The value type.
 * @param hash_fn The function to hash keys with, with signature size_t (const K*).
 * @param equal_fn The function to compare keys with, with signature bool (const K*, const K*).
 * Both are checked against K at compile time.
 * @note The map's address must stay stable while an iterator over it is in use.
 */
#define DECLARE_HASH_MAP(Name, K, V, hash_fn, equal_fn)                                            \
    [[maybe_unused]] static size_t Name##_hash_map_hash_untyped(const void* value) {               \
        return hash_fn((const K*)value);                                                           \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static bool Name##_hash_map_equal_untyped(const void* value1,                 \
                                                               const void* value2) {               \
        return equal_fn((const K*)value1, (const K*)value2);                                       \
    }                                                                                              \
                                                                                                   \
    struct Name##HashMap {                                                                         \
        struct HashMap inner;                                                                      \
    };                                                                                             \
                                                                                                   \
    struct Name##HashMapIterator {                                                                 \
        struct HashMapIterator inner;                                                              \
        const K* current_key;                                                                      \
        V* current_value;                                                                          \
    };                                                                                             \
                                                                                                   \
    [[maybe_unused]] static inline struct Name##HashMap Name##_hash_map_create(                    \
        struct Arena* arena) {                                                                     \
        const struct Name##HashMap result = {                                                      \
            .inner = hash_map_create(sizeof(K), sizeof(V), Name##_hash_map_hash_untyped,           \
                                     Name##_hash_map_equal_untyped, arena)};                       \
        return result;                                                                             \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline bool Name##_hash_map_try_get(                                   \
        const struct Name##HashMap* hash_map, const K* key, V* out_value) {                        \
        return hash_map_try_get(&hash_map->inner, key, out_value);                                 \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline V* Name##_hash_map_get_value_ptr(                               \
        struct Name##HashMap* hash_map, const K* key) {                                            \
        return (V*)hash_map_get_value_ptr(&hash_map->inner, key);                                  \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline V* Name##_hash_map_get_value_ptr_or_add_default(                \
        struct Name##HashMap* hash_map, const K* key) {                                            \
        return (V*)hash_map_get_value_ptr_or_add_default(&hash_map->inner, key);                   \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline bool Name##_hash_map_contains_key(                              \
        const struct Name##HashMap* hash_map, const K* key) {                                      \
        return hash_map_contains_key(&hash_map->inner, key);                                       \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline bool Name##_hash_map_try_add(struct Name##HashMap* hash_map,    \
                                                                const K* key, const V* value) {    \
        return hash_map_try_add(&hash_map->inner, key, value);                                     \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline void Name##_hash_map_ensure_capacity(                           \
        struct Name##HashMap* hash_map, size_t capacity) {                                         \
        hash_map_ensure_capacity(&hash_map->inner, capacity);                                      \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline size_t Name##_hash_map_size(                                    \
        const struct Name##HashMap* hash_map) {                                                    \
        return hash_map_size(&hash_map->inner);                                                    \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline bool Name##_hash_map_try_remove(struct Name##HashMap* hash_map, \
                                                                   const K* key) {                 \
        return hash_map_try_remove(&hash_map->inner, key);                                         \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline struct Name##HashMapIterator Name##_hash_map_iterator_create(   \
        const struct Name##HashMap* hash_map) {                                                    \
        const struct HashMapIterator inner = hash_map_iterator_create(&hash_map->inner);           \
        const struct Name##HashMapIterator result = {                                              \
            .inner = inner,                                                                        \
            .current_key = (const K*)inner.current_key,                                            \
            .current_value = (V*)inner.current_value,                                              \
        };                                                                                         \
        return result;                                                                             \
    }                                                                                              \
                                                                                                   \
    [[maybe_unused]] static inline bool Name##_hash_map_iterator_move_next(                        \
        struct Name##HashMapIterator* iter) {                                                      \
        if (!hash_map_iterator_move_next(&iter->inner)) {                                          \
            return false;                                                                          \
        }                                                                                          \
        iter->current_key = (const K*)iter->inner.current_key;                                     \
        iter->current_value = (V*)iter->inner.current_value;                                       \
        return true;                                                                               \
    }

#ifdef __cplusplus
}
#endif

#endif // AOC2025_LIB_HASH_MAP_H
