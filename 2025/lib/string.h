#ifndef AOC2025_LIB_STRING_H
#define AOC2025_LIB_STRING_H

#include "lib/arena.h"
#include "lib/string_view.h"
#include "lib/vector.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

struct String {
    Vector(char) char_buffer;
    struct Arena* arena;
};

struct String* string_create(const char* value, struct Arena* arena);

struct String* string_copy(const struct String* value);

void string_append(struct String* string, const char* value);

char* string_data(struct String* string);

size_t string_length(const struct String* string);

void string_trim_end(struct String* string, char target);

struct StringView string_to_string_view(struct String* string);

#ifdef __cplusplus
}
#endif

#endif // AOC2025_LIB_STRING_H
