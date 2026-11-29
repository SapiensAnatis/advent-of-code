//
// Created by jay on 10/03/2026.
//

#include "lib/hash_fns.h"

#include <stddef.h>
#include <stdint.h>

/**
 * @brief Mixes a value into an existing hash, boost::hash_combine-style, so that hashes of
 * composite keys depend on field order, e.g. (1, 2) and (2, 1) hash differently.
 * @param seed The hash so far.
 * @param value The hash of the next field.
 * @return The combined hash.
 */
size_t hash_combine(const size_t seed, const size_t value) {
    // 0x9e3779b97f4a7c15 is 2^64 / golden ratio, which spreads bits well
    return seed ^ (value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2));
}

size_t hash_int32(const int32_t* value) {
    // Negative numbers will be reinterpreted as very large numbers
    return *value;
}
bool equal_int32(const int32_t* value1, const int32_t* value2) { return *value1 == *value2; }

size_t hash_ptrdiff_t(const ptrdiff_t* value) { return *value; }
bool equal_ptrdiff_t(const ptrdiff_t* value1, const ptrdiff_t* value2) {
    return *value1 == *value2;
}
