#include "day04/day04.h"

#include "lib/arena.h"
#include "lib/debug.h"
#include "lib/file.h"
#include "lib/grid.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint8_t get_adjacent_paper_count(const struct Grid* grid, const grid_coord x,
                                        const grid_coord y) {
    const struct GridAdjacentSquares adjacent_squares = grid_get_adjacent_squares(grid, x, y);

    uint8_t paper_squares_count = 0;
    for (uint8_t i = 0; i < adjacent_squares.count; i++) {
        DEBUG_PRINT("Found adjacent square: %d", (int)adjacent_squares.squares[i]);
        if (adjacent_squares.squares[i] == '@') {
            paper_squares_count += 1;
        }
    }

    DEBUG_PRINT("Paper square count: %d", paper_squares_count);

    return paper_squares_count;
}

int32_t day04_part1(FILE* file, struct Arena* arena) {
    struct Grid* grid = grid_create(read_all_text(file, arena), arena);

    if (grid == nullptr) {
        assert(false && "failed to parse grid");
        abort();
    }

    int32_t accessible_squares_count = 0;

    for (grid_coord x = 0; x < grid->size_x; x++) {
        for (grid_coord y = 0; y < grid->size_y; y++) {
            const char square = grid_get_square(grid, x, y);
            if (square != '@') {
                continue;
            }

            const uint8_t paper_squares_count = get_adjacent_paper_count(grid, x, y);

            if (paper_squares_count < 4) {
                accessible_squares_count += 1;
                DEBUG_PRINT("Marking square as accessible");
            }
        }
    }

    return accessible_squares_count;
}

int32_t day04_part2(FILE* file, struct Arena* arena) {
    struct Grid* grid = grid_create(read_all_text(file, arena), arena);

    if (grid == nullptr) {
        assert(false && "failed to parse grid");
        abort();
    }

    struct GridPointVector points_to_edit = GridPoint_vector_create(arena);

    // Find initial squares that can be removed
    for (grid_coord x = 0; x < grid->size_x; x++) {
        for (grid_coord y = 0; y < grid->size_y; y++) {
            const char square = grid_get_square(grid, x, y);
            if (square != '@') {
                continue;
            }

            const uint8_t paper_squares_count = get_adjacent_paper_count(grid, x, y);

            if (paper_squares_count < 4) {
                // Reachable; can be removed
                struct GridPoint point = {.x = x, .y = y};
                GridPoint_vector_append(points_to_edit, &point);
            }
        }
    }

    // For each reachable square, update it, and then re-check its neighbours to see if those have
    // become reachable now.

    int32_t removed_paper_count = 0;

    do {
        struct GridPoint point;
        GridPoint_vector_pop(points_to_edit, &point);

        // The points we queue up are not guaranteed to be unique, so check if we have
        // already removed a paper roll here
        if (grid_get_square(grid, point.x, point.y) != '@') {
            continue;
        }

        grid_set_square(grid, point.x, point.y, '.');
        removed_paper_count += 1;

        const struct GridAdjacentPoints adjacent_points =
            grid_get_adjacent_points(grid, point.x, point.y);

        for (uint8_t i = 0; i < adjacent_points.count; i++) {
            const struct GridPoint neighbour_point = adjacent_points.points[i];

            if (grid_get_square(grid, neighbour_point.x, neighbour_point.y) != '@') {
                continue;
            }

            const uint8_t paper_squares_count =
                get_adjacent_paper_count(grid, neighbour_point.x, neighbour_point.y);

            if (paper_squares_count < 4) {
                GridPoint_vector_append(
                    points_to_edit,
                    &neighbour_point); // NOTE: this overwrites point, do not use after this point
            }
        }
    } while (GridPoint_vector_size(points_to_edit) > 0);

    return removed_paper_count;
}
