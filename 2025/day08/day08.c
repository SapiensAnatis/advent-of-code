#include "day08/day08.h"

#include "lib/arena.h"
#include "lib/debug.h"
#include "lib/fatal_error.h"
#include "lib/file.h"
#include "lib/string_split.h"
#include "lib/string_view.h"
#include "lib/vector.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct JunctionBox {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t circuit_no; // 0 = no circuit
};

DECLARE_VECTOR(JunctionBox, struct JunctionBox)

struct JunctionBoxPair {
    struct JunctionBox* box_1;
    struct JunctionBox* box_2;
    uint64_t distance_sq;
};

DECLARE_VECTOR(JunctionBoxPair, struct JunctionBoxPair)

static uint64_t calc_distance_sq(const struct JunctionBox* box_1, const struct JunctionBox* box_2) {
    const int64_t dx = (int64_t)box_1->x - (int64_t)box_2->x;
    const int64_t dy = (int64_t)box_1->y - (int64_t)box_2->y;
    const int64_t dz = (int64_t)box_1->z - (int64_t)box_2->z;

    return dx * dx + dy * dy + dz * dz;
}

static int compare_box_pairs(const struct JunctionBoxPair* box_a,
                             const struct JunctionBoxPair* box_b) {
    if (box_a->distance_sq < box_b->distance_sq) {
        return -1;
    }
    if (box_a->distance_sq > box_b->distance_sq) {
        return 1;
    }

    return 0;
}

DEFINE_VECTOR_COMPARATOR(JunctionBoxPair, compare_box_pairs)

static int compare_uint32_t_desc(const void* a, const void* b) {
    const uint32_t uint_a = *(uint32_t*)a;
    const uint32_t uint_b = *(uint32_t*)b;

    if (uint_a < uint_b) {
        return 1;
    }
    if (uint_a > uint_b) {
        return -1;
    }

    return 0;
}

static struct JunctionBoxVector parse_input(FILE* file, struct Arena* arena) {
    char buffer[256];

    struct JunctionBoxVector box_positions = JunctionBox_vector_create(arena);

    while (read_line(file, buffer, sizeof(buffer))) {
        struct StringSplitIterator iter = string_split_create(buffer, ",", STRING_SPLIT_DEFAULT);
        uint32_t coords[3];
        size_t coords_idx = 0;

        do {
            if (!string_view_try_parse_uint32(&iter.current_segment, &coords[coords_idx])) {
                FATAL_ERROR("Failed to parse number");
            }

            coords_idx += 1;
        } while (string_split_move_next(&iter));

        if (coords_idx != 3) {
            FATAL_ERROR("Wrong number of coordinates");
        }

        struct JunctionBox pos = {.x = coords[0], .y = coords[1], .z = coords[2], .circuit_no = 0};

        JunctionBox_vector_append(box_positions, &pos);
    }

    return box_positions;
}

static struct JunctionBoxPairVector pair_boxes(struct JunctionBoxVector box_positions,
                                               struct Arena* arena) {
    struct JunctionBoxPairVector box_pairs = JunctionBoxPair_vector_create(arena);
    for (size_t i = 0; i < JunctionBox_vector_size(box_positions); i++) {
        struct JunctionBox* box_1 = JunctionBox_vector_at(box_positions, i);
        uint64_t min_distance = UINT64_MAX;
        struct JunctionBox* min_distance_box = nullptr;

        for (size_t j = 0; j < JunctionBox_vector_size(box_positions); j++) {
            if (j == i) {
                continue;
            }

            struct JunctionBox* box_2 = JunctionBox_vector_at(box_positions, j);
            const uint64_t distance_sq = calc_distance_sq(box_1, box_2);

            if (distance_sq < min_distance) {
                min_distance = distance_sq;
                min_distance_box = box_2;
            }
        }

        if (min_distance_box == nullptr) {
            continue;
        }

        const struct JunctionBoxPair pair = {
            .box_1 = box_1, .box_2 = min_distance_box, .distance_sq = min_distance};

        JunctionBoxPair_vector_append(box_pairs, &pair);
    }

    JunctionBoxPair_vector_sort(box_pairs, compare_box_pairs_comparator);

    return box_pairs;
}

static struct JunctionBoxPairVector pair_boxes_limit(struct JunctionBoxVector box_positions,
                                                     size_t max_pair_count, struct Arena* arena) {
    struct JunctionBoxPairVector box_pairs = JunctionBoxPair_vector_create(arena);
    for (size_t i = 0; i < JunctionBox_vector_size(box_positions); i++) {
        struct JunctionBox* box_1 = JunctionBox_vector_at(box_positions, i);
        // We only need to check the second half of the array because we will make a pair for each box and use sorting to eliminate bad ones
        for (size_t j = i + 1; j < JunctionBox_vector_size(box_positions); j++) {
            struct JunctionBox* box_2 = JunctionBox_vector_at(box_positions, j);
            const uint64_t distance_sq = calc_distance_sq(box_1, box_2);

            const struct JunctionBoxPair pair = {
                .box_1 = box_1, .box_2 = box_2, .distance_sq = distance_sq};

            // We only need to check the N closest pairs, and if we don't impose some sort of
            // limit, as the input is 1000 lines, we will have 1000^2 = 1 million pairs in our
            // vector.
            if (JunctionBoxPair_vector_size(box_pairs) < max_pair_count) {
                JunctionBoxPair_vector_append(box_pairs, &pair);
                // TODO: perhaps a tree or some sort would be nice here for not requiring an
                // explicit sort step each time
                JunctionBoxPair_vector_sort(box_pairs, compare_box_pairs_comparator);
            } else {
                const struct JunctionBoxPair* furthest_pair =
                    JunctionBoxPair_vector_back(box_pairs);
                if (pair.distance_sq < furthest_pair->distance_sq) {
                    JunctionBoxPair_vector_pop(box_pairs, nullptr);
                    JunctionBoxPair_vector_append(box_pairs, &pair);
                    // Sort again: new pair might not belong at the end of the vector.
                    JunctionBoxPair_vector_sort(box_pairs, compare_box_pairs_comparator);
                }
            }
        }
    }

    return box_pairs;
}

struct BoxConnectionContext {
    uint32_t circuit_no_counter;
    uint32_t last_connected_x_coords[2];
};

static bool maybe_connect_boxes(struct JunctionBoxPair* pair,
                                struct JunctionBoxVector box_positions,
                                struct BoxConnectionContext* ctx) {
    const uint32_t next_circuit_no = ++ctx->circuit_no_counter;

    bool made_connection = false;

    if (pair->box_1->circuit_no == 0 && pair->box_2->circuit_no == 0) {
        // Create a new circuit
        DEBUG_PRINT("Connecting Box(%u,%u,%u) to Box(%u,%u,%u) in new circuit %d", pair->box_1->x,
                    pair->box_1->y, pair->box_1->z, pair->box_2->x, pair->box_2->y, pair->box_2->z,
                    next_circuit_no);

        pair->box_1->circuit_no = next_circuit_no;
        pair->box_2->circuit_no = next_circuit_no;

        made_connection = true;
    } else if (pair->box_1->circuit_no == 0) {
        // Join box 1 into box 2's circuit
        DEBUG_PRINT("Connecting Box(%u,%u,%u) to Box(%u,%u,%u) in box 2's circuit %d",
                    pair->box_1->x, pair->box_1->y, pair->box_1->z, pair->box_2->x, pair->box_2->y,
                    pair->box_2->z, pair->box_2->circuit_no);

        pair->box_1->circuit_no = pair->box_2->circuit_no;

        made_connection = true;
    } else if (pair->box_2->circuit_no == 0) {
        // Join box 2 into box 1's circuit
        DEBUG_PRINT("Connecting Box(%u,%u,%u) to Box(%u,%u,%u) in box 1's circuit %d",
                    pair->box_1->x, pair->box_1->y, pair->box_1->z, pair->box_2->x, pair->box_2->y,
                    pair->box_2->z, pair->box_1->circuit_no);

        pair->box_2->circuit_no = pair->box_1->circuit_no;

        made_connection = true;
    } else if (pair->box_2->circuit_no != pair->box_1->circuit_no) { // Merge circuits
        DEBUG_PRINT("Merging Box(%u,%u,%u) circuit %d with Box(%u,%u,%u) circuit %d into new "
                    "circuit %d",
                    pair->box_1->x, pair->box_1->y, pair->box_1->z, pair->box_1->circuit_no,
                    pair->box_2->x, pair->box_2->y, pair->box_2->z, pair->box_2->circuit_no,
                    next_circuit_no);

        const uint32_t target_circuit_no_1 = pair->box_1->circuit_no;
        const uint32_t target_circuit_no_2 = pair->box_2->circuit_no;

        for (size_t j = 0; j < JunctionBox_vector_size(box_positions); j++) {
            struct JunctionBox* box = JunctionBox_vector_at(box_positions, j);
            if (box->circuit_no == target_circuit_no_1 || box->circuit_no == target_circuit_no_2) {
                DEBUG_PRINT("Moving Box(%u,%u,%u) from circuit %d to circuit %d", box->x, box->y,
                            box->z, box->circuit_no, next_circuit_no);
                box->circuit_no = next_circuit_no;
            }
        }

        made_connection = true;
    } else {
        DEBUG_PRINT("Cannot connect Box(%u,%u,%u) to Box(%u,%u,%u): both already members of "
                    "the same circuit %d and %d",
                    pair->box_1->x, pair->box_1->y, pair->box_1->z, pair->box_2->x, pair->box_2->y,
                    pair->box_2->z, pair->box_1->circuit_no, pair->box_2->circuit_no);
    }

    if (made_connection) {
        ctx->last_connected_x_coords[0] = pair->box_1->x;
        ctx->last_connected_x_coords[1] = pair->box_2->x;
    }

    return made_connection;
}

uint32_t day08_part1(FILE* file, bool example, struct Arena* arena) {
    struct BoxConnectionContext ctx = {};

    struct JunctionBoxVector box_positions = parse_input(file, arena);

    const size_t max_pair_count = example ? 10 : 1000;

    struct JunctionBoxPairVector box_pairs = pair_boxes_limit(box_positions, max_pair_count, arena);

    // Iterate through the sorted vector
    for (size_t i = 0; i < JunctionBoxPair_vector_size(box_pairs); i++) {
        struct JunctionBoxPair* pair = JunctionBoxPair_vector_at(box_pairs, i);
        maybe_connect_boxes(pair, box_positions, &ctx);
    }

    static constexpr size_t circuit_array_len =
        1001; // starts at 1 and evaluates up to 1000 circuits

    uint32_t circuit_sizes[circuit_array_len] = {0};
    for (size_t j = 0; j < JunctionBox_vector_size(box_positions); j++) {
        const struct JunctionBox* box = JunctionBox_vector_at(box_positions, j);
        assert(box->circuit_no < circuit_array_len);
        if (box->circuit_no != 0) {
            circuit_sizes[box->circuit_no] += 1;
        }
    }

    for (size_t i = 1; i < 10; i++) {
        DEBUG_PRINT("Circuit no. %zu has size %d", i, circuit_sizes[i]);
    }

    qsort(circuit_sizes, sizeof(circuit_sizes) / sizeof(uint32_t), sizeof(uint32_t),
          compare_uint32_t_desc);

    DEBUG_PRINT("Largest circuits: %u, %u, and %u\n", circuit_sizes[0], circuit_sizes[1],
                circuit_sizes[2]);

    const uint32_t result = circuit_sizes[0] * circuit_sizes[1] * circuit_sizes[2];

    return result;
}

uint64_t day08_part2(FILE* file, struct Arena* arena) {
    struct BoxConnectionContext ctx = {};

    Vector(JunctionBox) box_positions = parse_input(file, arena);
    Vector(JunctionBoxPair) box_pairs = pair_boxes(box_positions, arena);

    DEBUG_PRINT("Got %zu box pairs", JunctionBoxPair_vector_size(box_pairs));

    for (size_t i = 0; i < JunctionBoxPair_vector_size(box_pairs); i++) {
        struct JunctionBoxPair* pair = JunctionBoxPair_vector_at(box_pairs, i);

        DEBUG_PRINT("Pair{x1=%d,y1=%d,z1=%d, x2=%d,y2=%d,z2=%d}", pair->box_1->x, pair->box_1->y,
                    pair->box_1->z, pair->box_2->x, pair->box_2->y, pair->box_2->z);
    }

    bool any_connection_made = false;
    do {
        any_connection_made = false;

        for (size_t i = 0; i < JunctionBoxPair_vector_size(box_pairs); i++) {
            struct JunctionBoxPair* pair = JunctionBoxPair_vector_at(box_pairs, i);
            any_connection_made |= maybe_connect_boxes(pair, box_positions, &ctx);
        }
    } while (any_connection_made);

    DEBUG_PRINT("Last connected x co-ordinates: %d and %d", ctx.last_connected_x_coords[0],
                ctx.last_connected_x_coords[1]);

    return ctx.last_connected_x_coords[0] * ctx.last_connected_x_coords[1];
}
