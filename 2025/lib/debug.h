#ifndef AOC2025_LIB_DEBUG_H
#define AOC2025_LIB_DEBUG_H

// IWYU pragma: always_keep — this header re-exports inttypes.h for use in DEBUG_PRINT format strings
#include <inttypes.h> // IWYU pragma: export

// Define this in CMakePresets.json
// #define DEBUG_PRINT_ENABLED 1

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __GNUC__
#define AOC2025_LIB_PRINTF_FORMAT(fmt_idx, args_idx)                                               \
    __attribute__((format(printf, fmt_idx, args_idx)))
#else
#define AOC2025_LIB_PRINTF_FORMAT(fmt_idx, args_idx)
#endif

void debug_print(const char* file, int line, const char* fmt, ...) AOC2025_LIB_PRINTF_FORMAT(3, 4);

// We're using a constant rather than #defining the macro to nothing, as this allows for calls to be
// checked to be valid even when debug printing is disabled. The compiler is able to remove the call
// before emitting the assembly anyway, so both approaches should produce identical codegen.

constexpr bool AOC2025_DEBUG_PRINT_ENABLED =
#ifdef DEBUG_PRINT_ENABLED
    true;
#else
    false;
#endif

#define DEBUG_PRINT(fmt, ...)                                                                      \
    do {                                                                                           \
        if (AOC2025_DEBUG_PRINT_ENABLED) {                                                         \
            debug_print(__FILE__, __LINE__, fmt __VA_OPT__(, ) __VA_ARGS__);                       \
        }                                                                                          \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif // AOC2025_LIB_DEBUG_H
