#include "lib/file.h"

#include "lib/arena.h"
#include "lib/fatal_error.h"
#include "lib/string.h"

#include <assert.h>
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
    char* newline_ptr = nullptr;
    char* write_position = buffer;
    size_t remaining_size = buffer_size;

    char internal_buffer[128];

    do {
        // fgets stops if a newline is found
        const char* fgets_result = fgets(internal_buffer, sizeof(internal_buffer), file);
        if (fgets_result == nullptr) {
            // Read error or EOF
            if (ferror(file)) {
                perror("read_line");
                abort();
            }

            // We may be reading a file that doesn't end with a trailing newline - return true if we
            // have reached EOF but managed to read some stuff beforehand
            bool wrote_to_buffer = write_position != buffer;

            if (wrote_to_buffer) {
                if (remaining_size > 0) {
                *write_position = '\0';
                } else {
                    FATAL_ERROR("buffer too small to contain line");
                }
            }
            
            return wrote_to_buffer;
        }

        newline_ptr = strstr(internal_buffer, "\n");
        const size_t read_size = strlen(internal_buffer);
        if (newline_ptr) {
            *newline_ptr = '\0'; // Don't include newline in returned string
        }

        if (read_size > remaining_size) {
            FATAL_ERROR("buffer too small to contain line");
        }

        memcpy(write_position, internal_buffer, read_size);
        write_position += read_size;
        remaining_size -= read_size;
    } while (newline_ptr == nullptr);

    return true;
}
