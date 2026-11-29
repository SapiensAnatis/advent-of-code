#include "lib/string.h"

#include "lib/arena.h"
#include "lib/debug.h"
#include "lib/string_view.h"
#include "lib/vector.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

static constexpr char NULL_TERMINATOR = '\0';

[[maybe_unused]] static bool string_is_null_terminated(const struct String* string) {
    const char* last_char =
        char_vector_at(string->char_buffer, char_vector_size(string->char_buffer) - 1);
    return *last_char == '\0';
}

struct String* string_create(const char* value, struct Arena* arena) {
    struct String* result = ARENA_ALLOC(arena, struct String);

    result->char_buffer = char_vector_create(arena);

    char_vector_append_range(result->char_buffer, value, strlen(value));
    char_vector_append(result->char_buffer, &NULL_TERMINATOR);

    return result;
}

struct String* string_copy(const struct String* value) {
    // Bypass const; we aren't going to mutate and will just immediately copy
    const char* data = string_data((struct String*)value);
    return string_create(data, value->arena);
}

void string_append(struct String* string, const char* value) {
    assert(string_is_null_terminated(string));
    char_vector_pop(string->char_buffer, nullptr); // Remove existing null terminator
    char_vector_append_range(string->char_buffer, value, strlen(value));
    char_vector_append(string->char_buffer, &NULL_TERMINATOR);
}

void string_trim_end(struct String* string, const char target) {
    // -2: last index (size - 1) is \0, last char is at (size - 2)
    assert(string_is_null_terminated(string));
    char* current_ending =
        char_vector_at(string->char_buffer, char_vector_size(string->char_buffer) - 2);

    DEBUG_PRINT("Trimming string. Current ending: %d, target for removal: %d", (int)*current_ending,
                (int)target);

    while (*current_ending == target) {
        DEBUG_PRINT("Removing one character");
        char_vector_pop(string->char_buffer, nullptr); // pop current null terminator
        char_vector_pop(string->char_buffer, nullptr); // pop character to trim
        char_vector_append(string->char_buffer,
                           &NULL_TERMINATOR); // re-insert null terminator where trimmed char was
    }
}

struct StringView string_to_string_view(struct String* string) {
    const struct StringView result = {.data = string_data(string), .length = string_length(string)};
    return result;
}

char* string_data(struct String* string) { return char_vector_data(string->char_buffer); }

size_t string_length(const struct String* string) {
    // Exclude the null terminator, matching strlen
    assert(string_is_null_terminated(string));
    return char_vector_size(string->char_buffer) - 1;
}
