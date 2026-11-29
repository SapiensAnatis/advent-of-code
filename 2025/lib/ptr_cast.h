#ifndef AOC2025_LIB_PTR_CAST_H
#define AOC2025_LIB_PTR_CAST_H

// Headers using this are also compiled as C++ by the tests, where void* doesn't implicitly convert
// and C-style casts are flagged by clang-tidy
#ifdef __cplusplus
#define AOC_PTR_CAST(T, p) static_cast<T>(p)
#else
#define AOC_PTR_CAST(T, p) ((T)(p))
#endif

#endif // AOC2025_LIB_PTR_CAST_H
