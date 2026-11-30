#include "lib/file.h"

#include "lib/arena.h"
#include "lib/fatal_error.h"
#include "lib/string.h"

#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE* get_example_input(int day) {
    char filename[32];
    sprintf(filename, "./day%02d/example.txt", day);
    auto file = fopen(filename, "r");

    if (file == nullptr) {
        perror("get_example_input");
        abort();
    }

    return file;
}

FILE* get_real_input(int day) {
    char filename[32];
    sprintf(filename, "./day%02d/input.txt", day);
    auto file = fopen(filename, "r");

    if (file == nullptr) {
        perror("get_real_input");
        fprintf(stderr, "get_real_input: check the gitignored input file at %s exists", filename);
        abort();
    }

    return file;
}

struct String* read_all_text(FILE* file, struct Arena* arena) {
    char internal_buffer[1024];

    struct String* result = string_create("", arena);
    size_t bytes_read = 0;

    while ((bytes_read = fread(internal_buffer, sizeof(char), sizeof(internal_buffer) - 1, file)),
           bytes_read != 0) {
        if (ferror(file) != 0) {
            FATAL_ERROR("ferror detected");
        }

        if (bytes_read >= sizeof(internal_buffer)) {
            FATAL_ERROR("buffer too small (fread gave us too much?)");
        }

        internal_buffer[bytes_read] = '\0';
        string_append(result, internal_buffer);
    }

    return result;
}

bool read_line(FILE* file, char* buffer, const size_t buffer_size) {
    assert(buffer_size < INT_MAX);

    // fgets stops if a newline is found
    const char* fgets_result = fgets(buffer, (int)buffer_size, file);
    if (fgets_result == nullptr) {
        // Read error or EOF
        if (ferror(file)) {
            perror("read_line");
            abort();
        }
        return false;
    }

    const size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0'; // Don't include newline in returned string
        return true;
    }

    const int next = fgetc(file);
    if (next == EOF || next == '\n') {
        // Last line of file that doesn't end in a newline, or buffer was exact same length as line
        return true;
    }

    FATAL_ERROR("provided buffer too small to contain line");
}
