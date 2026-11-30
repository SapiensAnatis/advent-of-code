//
// Created by jay on 07/03/2026.
//

#ifndef AOC2025_LIB_GRID_H
#define AOC2025_LIB_GRID_H

#include "lib/arena.h"
#include "lib/vector.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef ptrdiff_t grid_coord;

struct Grid {
    struct String* data; // Not StringView: helpful to be able to edit squares
    grid_coord size_x;
    grid_coord size_y;
    struct Arena* arena;
};

struct GridPoint {
    grid_coord x;
    grid_coord y;
};

DECLARE_VECTOR(GridPoint, struct GridPoint)

struct GridAdjacentSquares {
    uint8_t count;
    char squares[8];
};

struct GridAdjacentPoints {
    uint8_t count;
    struct GridPoint points[8];
};

struct Grid* grid_create(struct String* data, struct Arena* arena);

struct Grid* grid_copy(const struct Grid* source);

char grid_get_square(const struct Grid* grid, grid_coord x, grid_coord y);

bool grid_set_square(struct Grid* grid, grid_coord x, grid_coord y, char value);

void grid_print(const struct Grid* grid);

struct GridAdjacentSquares grid_get_adjacent_squares(const struct Grid* grid, grid_coord x,
                                                     grid_coord y);

size_t hash_grid_point(const struct GridPoint* point);

bool equal_grid_point(const struct GridPoint* point1, const struct GridPoint* point2);

struct GridAdjacentPoints grid_get_adjacent_points(const struct Grid* grid, grid_coord x,
                                                   grid_coord y);

#ifdef __cplusplus
}
#endif

#endif // AOC2025_LIB_GRID_H
