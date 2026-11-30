//
// Created by jay on 10/03/2026.
//

#ifndef AOC2025_LIB_HASH_FNS_H
#define AOC2025_LIB_HASH_FNS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef size_t (*HashFn)(const void*);
typedef bool (*EqualFn)(const void*, const void*);

// Typed hash/equality functions for use with DECLARE_HASH_MAP / DECLARE_HASH_SET, which wrap them
// into HashFn / EqualFn and check them against the key type.

size_t hash_combine(size_t seed, size_t value);

size_t hash_int32(const int32_t* value);
bool equal_int32(const int32_t* value1, const int32_t* value2);

size_t hash_ptrdiff_t(const ptrdiff_t* value);
bool equal_ptrdiff_t(const ptrdiff_t* value1, const ptrdiff_t* value2);

#ifdef __cplusplus
}
#endif

#endif // AOC2025_LIB_HASH_FNS_H
