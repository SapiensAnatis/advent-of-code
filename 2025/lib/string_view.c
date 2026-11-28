#include "lib/string_view.h"

#include "lib/debug.h"
#include "lib/arena.h"

#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

char* string_view_to_string(const struct StringView* view, struct Arena* arena) {
    // String views are not guaranteed to be null terminated, so conversion to a C string requires
    // making a copy
    char* buffer = ARENA_ALLOC_N(arena, char, view->length + 1);
    memcpy(buffer, view->data, view->length);
    buffer[view->length] = '\0';

    return buffer;
}

/**
 * Find a character in a string view.
 * @param haystack The input view.
 * @param needle The character to search for.
 * @param start Offset index at which to start the search.
 * @return The index at which the character was found, or -1 if it was not found.
 */
ptrdiff_t string_view_find_char(const struct StringView* haystack, const char needle,
                                const ptrdiff_t start) {
    if (haystack->length >= PTRDIFF_MAX) {
        assert(false && "string view too long");
    }

    // start == length is a valid (empty) search, e.g. continuing after a trailing delimiter
    if (start > (ptrdiff_t)haystack->length) {
        assert(false && "start > haystack.length");
        return -1;
    }

    for (size_t i = start; i < haystack->length; i++) {
        if (haystack->data[i] == needle) {
            return (ptrdiff_t)i;
        }
    }

    return -1;
}

/**
 * Tries to parse a StringView to an int32_t.
 * @param view The input view.
 * @param out_result Pointer to result. Will not be written to if this returns false.
 * @return A boolean indicating whether the parsing succeeded or not.
 */
bool string_view_try_parse_int32(const struct StringView* view, int32_t* out_result) {
    long tmp_result = 0;
    const bool result = string_view_try_parse_int64(view, &tmp_result);
    if (result && tmp_result <= INT_MAX && tmp_result >= INT_MIN) {
        *out_result = (int)tmp_result;
        return true;
    }

    return false;
}

/**
 * Tries to parse a StringView to an int64_t.
 * @param view The input view.
 * @param out_result Pointer to result. Will not be written to if this returns false.
 * @return A boolean indicating whether the parsing succeeded or not.
 */
bool string_view_try_parse_int64(const struct StringView* view, int64_t* out_result) {
    int64_t result = 0;

    for (size_t i = 0; i < view->length; i++) {
        if (result > INT64_MAX / 10) {
            return false;
        }

        result *= 10;

        const char ch = view->data[i];
        if (ch >= '0' && ch <= '9') {
            const int digit = ch - '0';
            if (result > INT64_MAX - digit) {
                return false;
            }

            result += digit;
        } else {
            DEBUG_PRINT("Found non-digit character: %c", ch);
            return false;
        }
    }

    *out_result = result;
    return true;
}

/**
 * Tries to parse a StringView to an uint64_t.
 * @param view The input view.
 * @param out_result Pointer to result. Will not be written to if this returns false.
 * @return A boolean indicating whether the parsing succeeded or not.
 */
bool string_view_try_parse_uint32(const struct StringView* view, uint32_t* out_result) {
    int64_t tmp_result = 0;
    const bool result = string_view_try_parse_int64(view, &tmp_result);
    if (result && tmp_result <= UINT32_MAX && tmp_result >= 0) {
        *out_result = (uint32_t)tmp_result;
        return true;
    }

    return false;
}
