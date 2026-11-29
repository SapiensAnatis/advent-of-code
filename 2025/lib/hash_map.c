//
// Created by jay on 09/03/2026.
//
#include "lib/hash_map.h"

#include "lib/arena.h"
#include "lib/debug.h"
#include "lib/fatal_error.h"
#include "lib/hash_fns.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static constexpr size_t INITIAL_BUCKETS_SIZE = 10;
static constexpr double RESIZE_LOAD_FACTOR = 0.75; // from Java

static size_t get_bucket_index(const size_t buckets_len, const HashFn hash_fn, const void* key) {
    const size_t hash = hash_fn(key);
    const size_t index = hash % buckets_len;
    return index;
}

static struct HashMapBucket* hash_map_get_bucket(const struct HashMap* hash_map, const void* key) {
    const size_t index = get_bucket_index(hash_map->buckets_len, hash_map->hash_fn, key);
    return &hash_map->buckets[index];
}

static struct HashMapEntry hash_map_create_new_entry(const struct HashMap* hash_map,
                                                     const void* key, const void* value) {
    struct HashMapEntry new_entry;
    new_entry.key =
        arena_alloc_aligned(hash_map->arena, hash_map->key_size, alignof(max_align_t)).ptr;
    new_entry.value =
        arena_alloc_aligned(hash_map->arena, hash_map->value_size, alignof(max_align_t)).ptr;

    if (new_entry.key == nullptr || new_entry.value == nullptr) {
        FATAL_ERROR("Failed to allocate hash map entry key and value");
    }

    memcpy(new_entry.key, key, hash_map->key_size);

    if (value != nullptr) {
        memcpy(new_entry.value, value, hash_map->value_size);
    } else {
        // Adding a default entry
        memset(new_entry.value, 0, hash_map->value_size);
    }

    return new_entry;
}

/**
 * Get the pointer to entry corresponding to a key.
 * @param hash_map The hash map to search.
 * @param key The key to search for.
 * @return A pointer to the entry corresponding to the key, or nullptr if not found.
 */
static const struct HashMapEntry* hash_map_get_entry_ptr(const struct HashMap* hash_map,
                                                         const void* key) {
    const struct HashMapBucket* bucket = hash_map_get_bucket(hash_map, key);
    if (bucket->entries.inner == nullptr) {
        return nullptr;
    }

    for (size_t i = 0; i < HashMapEntry_vector_size(bucket->entries); i++) {
        const struct HashMapEntry* entry = HashMapEntry_vector_at(bucket->entries, i);
        if (hash_map->equal_fn(key, entry->key)) {
            return entry;
        }
    }

    return nullptr;
}

static void hash_map_resize_if_needed(struct HashMap* hash_map) {
    const double current_load =
        (double)hash_map->total_values_count / (double)hash_map->buckets_len;

    if (current_load > RESIZE_LOAD_FACTOR) {
        DEBUG_PRINT("Resizing hash map due to exceeded load factor: current = %.3f (%zu entries / "
                    "%zu buckets)",
                    current_load, hash_map->total_values_count, hash_map->buckets_len);

        const size_t new_buckets_len = hash_map->buckets_len * 2;
        DEBUG_PRINT("New size: %zu buckets", new_buckets_len);

        hash_map_ensure_capacity(hash_map, new_buckets_len);
    }
}

/**
 * Creates a new hash map.
 * @param key_size The size of the key type.
 * @param value_size The size of the value type.
 * @param hash_fn The function that should be used to hash keys.
 * @param equal_fn The function that should be used to compare the equality of keys.
 * @param arena The arena to use for allocation.
 * @return A hash map struct.
 */
struct HashMap hash_map_create(const size_t key_size, const size_t value_size, const HashFn hash_fn,
                               const EqualFn equal_fn, struct Arena* arena) {
    struct HashMapBucket* hash_map_buckets =
        ARENA_ALLOC_N(arena, struct HashMapBucket, INITIAL_BUCKETS_SIZE);

    // n.b. MUST zero, as we often access new buckets and check if the vector is a nullptr, for lazy
    // creation, but this is UB if we do not zero the bucket array
    memset(hash_map_buckets, 0, sizeof(struct HashMapBucket) * INITIAL_BUCKETS_SIZE);

    const struct HashMap hash_map = {
        .buckets = hash_map_buckets,
        .buckets_len = INITIAL_BUCKETS_SIZE,
        .value_size = value_size,
        .key_size = key_size,
        .hash_fn = hash_fn,
        .equal_fn = equal_fn,
        .arena = arena,
    };

    return hash_map;
}

/**
 * Tries to retrieve a value from the hash map with the given key.
 * @param hash_map The hash map in which to search for the key.
 * @param key The key to search for.
 * @param out_value If the value is found, the destination to write it to. Must not be
 * nullptr.
 * @return A boolean indicating whether the value was found.
 */
bool hash_map_try_get(const struct HashMap* hash_map, const void* key, void* out_value) {
    const struct HashMapEntry* entry = hash_map_get_entry_ptr(hash_map, key);
    if (entry != nullptr) {
        memcpy(out_value, entry->value, hash_map->value_size);
        return true;
    }

    return false;
}

/**
 *
 * @param hash_map The hash map to search in.
 * @param key The key to get the value pointer for.
 * @return A pointer to the value, or nullptr if the value was not found.
 */
void* hash_map_get_value_ptr(struct HashMap* hash_map, const void* key) {
    // We could have just added hash_map_get_entry_ptr to the header, but I didn't want to expose
    // HashMapEntry structs as that would allow modifications of keys which would be bad
    const struct HashMapEntry* entry = hash_map_get_entry_ptr(hash_map, key);
    if (entry != nullptr) {
        return entry->value;
    }

    return nullptr;
}

/**
 * Gets a pointer to a value, or if it is not in the hash map, adds a default value and returns
 * a pointer to that.
 * @param hash_map The hash map to search.
 * @param key The key to search for.
 * @return A pointer to a value.
 * @note The default value is constructed by zeroing out memory of size value_size.
 */
void* hash_map_get_value_ptr_or_add_default(struct HashMap* hash_map, const void* key) {
    // Get bucket, not entry, to avoid rehashing
    struct HashMapBucket* bucket = hash_map_get_bucket(hash_map, key);

    if (bucket->entries.inner != nullptr) {
        for (size_t i = 0; i < HashMapEntry_vector_size(bucket->entries); i++) {
            const struct HashMapEntry* entry = HashMapEntry_vector_at(bucket->entries, i);
            if (hash_map->equal_fn(key, entry->key)) {
                return entry->value;
            }
        }
    }

    if (bucket->entries.inner == nullptr) {
        bucket->entries = HashMapEntry_vector_create(hash_map->arena);
    }

    const struct HashMapEntry new_entry = hash_map_create_new_entry(hash_map, key, nullptr);

    HashMapEntry_vector_append(bucket->entries, &new_entry);

    hash_map->total_values_count += 1;
    hash_map_resize_if_needed(hash_map);

    // Valid because vector_append does a shallow copy so the pointer is the same
    return new_entry.value;
}

/**
 * Checks whether a key exists in the hash map.
 * @param hash_map The hash map to search.
 * @param key The key to search for.
 * @return True if the key has been added to the hash map (with any value), false otherwise.
 */
bool hash_map_contains_key(const struct HashMap* hash_map, const void* key) {
    return hash_map_get_entry_ptr(hash_map, key) != nullptr;
}

/**
 * Tries to add a value to the hash map with the given key.
 * @param hash_map The hash map to add to.
 * @param key The key to add at.
 * @param value The value to add.
 * @return A boolean - if true the value was added, if false, the value already existed in
 * the hash map.
 */
bool hash_map_try_add(struct HashMap* hash_map, const void* key, const void* value) {
    struct HashMapBucket* bucket = hash_map_get_bucket(hash_map, key);

    if (bucket->entries.inner == nullptr) {
        bucket->entries = HashMapEntry_vector_create(hash_map->arena);
    }

    for (size_t i = 0; i < HashMapEntry_vector_size(bucket->entries); i++) {
        const struct HashMapEntry* entry = HashMapEntry_vector_at(bucket->entries, i);
        if (hash_map->equal_fn(key, entry->key)) {
            // Value already exists
            DEBUG_PRINT("Value to add already existed in hash map");
            return false;
        }
    }

    const struct HashMapEntry new_entry = hash_map_create_new_entry(hash_map, key, value);
    HashMapEntry_vector_append(bucket->entries, &new_entry);

    hash_map->total_values_count += 1;

    // Only bother doing the resize routine after writing
    hash_map_resize_if_needed(hash_map);

    return true;
}

/**
 * Ensure that the hash map has at least a given number of buckets.
 * @param hash_map The hash map to potentially resize.
 * @param capacity The desired bucket count.
 */
void hash_map_ensure_capacity(struct HashMap* hash_map, const size_t capacity) {
    size_t new_buckets_len = hash_map->buckets_len;
    while (new_buckets_len != 0 && new_buckets_len < capacity) {
        new_buckets_len *= 2;
    }

    if (new_buckets_len <= hash_map->buckets_len) {
        return;
    }

    struct HashMapBucket* new_buckets =
        ARENA_ALLOC_N(hash_map->arena, struct HashMapBucket, new_buckets_len);
    memset(new_buckets, 0, sizeof(struct HashMapBucket) * new_buckets_len);

    hash_map->total_values_count = 0;

    for (size_t i = 0; i < hash_map->buckets_len; i++) {
        const struct HashMapBucket* bucket = &hash_map->buckets[i];

        if (bucket->entries.inner == nullptr) {
            continue; // No work to do
        }

        while (HashMapEntry_vector_size(bucket->entries) > 0) {
            struct HashMapEntry old_entry;
            HashMapEntry_vector_pop(bucket->entries, &old_entry);

            const size_t new_bucket_idx =
                get_bucket_index(new_buckets_len, hash_map->hash_fn, old_entry.key);
            struct HashMapBucket* new_bucket = &new_buckets[new_bucket_idx];

            if (new_bucket->entries.inner == nullptr) {
                new_bucket->entries = HashMapEntry_vector_create(hash_map->arena);
            }

            // Move semantics!!!!
            HashMapEntry_vector_append(new_bucket->entries, &old_entry);
            hash_map->total_values_count += 1;
        }
    }

    hash_map->buckets = new_buckets;
    hash_map->buckets_len = new_buckets_len;
}

/**
 * Gets the number of entries in the provided hash map.
 * @param hash_map The hash map to get the size of.
 * @return The number of entries in the hash map.
 */
size_t hash_map_size(const struct HashMap* hash_map) { return hash_map->total_values_count; }

/**
 * Remove an element from the hash map.
 * @param hash_map The hash map to remove an item from.
 * @param key The key of the entry to be removed.
 * @return True if the item was found and removed, otherwise false.
 */
bool hash_map_try_remove(struct HashMap* hash_map, const void* key) {
    struct HashMapBucket* bucket = hash_map_get_bucket(hash_map, key);

    if (bucket->entries.inner != nullptr && HashMapEntry_vector_size(bucket->entries) != 0) {
        for (size_t i = 0; i < HashMapEntry_vector_size(bucket->entries); i++) {
            const struct HashMapEntry* entry = HashMapEntry_vector_at(bucket->entries, i);
            if (hash_map->equal_fn(key, entry->key)) {
                HashMapEntry_vector_remove_at(bucket->entries, i);
                hash_map->total_values_count -= 1;
                return true;
            }
        }
    }

    return false;
}

/**
 * Creates an iterator over the hash map's values.
 * @param hash_map The hash map to iterate over.
 * @return An iterator, whose value field can be used to access a value in the hash map.
 * @note The order that entries in the map are yielded in is effectively random as it is based on
 * their hash and the size of the bucket array.
 * @note It is illegal to call this function with an empty hash map.
 */
struct HashMapIterator hash_map_iterator_create(const struct HashMap* hash_map) {
    for (size_t bucket_idx = 0; bucket_idx < hash_map->buckets_len; bucket_idx++) {
        const struct HashMapBucket* bucket = &hash_map->buckets[bucket_idx];
        if (bucket->entries.inner != nullptr && HashMapEntry_vector_size(bucket->entries) != 0) {
            const struct HashMapEntry* entry = HashMapEntry_vector_at(bucket->entries, 0);
            return (struct HashMapIterator){
                .hash_map = hash_map,
                .bucket_idx = bucket_idx,
                .bucket_entry_idx = 0,
                .current_key = entry->key,
                .current_value = entry->value,
            };
        }
    }

    // We need to give an iterator with a valid current_key and current_entry, to match behaviour
    // with the StringSplitIterators that instantly are valid and are used with do/while loops.
    // Unfortunately we can't do that if there are no entries as we can't get a current_key or
    // current_value pointer.
    FATAL_ERROR("Attempted to create iterator over empty hash map");
}

/**
 * Advances the iterator to the next value in the hash map.
 * @param iter The iterator to advance.
 * @return True if the iterator was advanced to a valid next value, false if there are no more
 * values to iterate over.
 */
bool hash_map_iterator_move_next(struct HashMapIterator* iter) {
    const struct HashMapBucket* current_bucket = &iter->hash_map->buckets[iter->bucket_idx];

    if (iter->bucket_entry_idx + 1 < HashMapEntry_vector_size(current_bucket->entries)) {
        iter->bucket_entry_idx += 1;

        const struct HashMapEntry* entry =
            HashMapEntry_vector_at(current_bucket->entries, iter->bucket_entry_idx);
        iter->current_key = entry->key;
        iter->current_value = entry->value;

        return true;
    }

    for (size_t bucket_idx = iter->bucket_idx + 1; bucket_idx < iter->hash_map->buckets_len;
         bucket_idx++) {
        const struct HashMapBucket* bucket = &iter->hash_map->buckets[bucket_idx];
        if (bucket->entries.inner != nullptr && HashMapEntry_vector_size(bucket->entries) != 0) {
            iter->bucket_idx = bucket_idx;
            iter->bucket_entry_idx = 0;

            const struct HashMapEntry* entry = HashMapEntry_vector_at(bucket->entries, 0);
            iter->current_key = entry->key;
            iter->current_value = entry->value;

            return true;
        }
    }

    return false;
}
