extern "C" {
#include "day03/day03.h"
#include "lib/file.h"
}

#include "gtest/gtest.h"
#include "test_utils.hpp"

#include <cinttypes>
#include <cstdint>
#include <cstdio>

namespace {
class Day03Test : public ArenaTest<> {};
} // namespace

TEST_F(Day03Test, Part1Example) {
    FILE* const example = get_example_input(3);

    const int64_t answer = day03_part1(example, arena.get());
    printf("answer = %" PRId64 "\n", answer);

    ASSERT_EQ(357, answer);
}

TEST_F(Day03Test, Part1Real) {
    FILE* const real = get_real_input(3);

    const int64_t answer = day03_part1(real, arena.get());
    printf("answer = %" PRId64 "\n", answer);
}

TEST_F(Day03Test, Part2Example) {
    FILE* const example = get_example_input(3);

    const int64_t answer = day03_part2(example, arena.get());
    printf("answer = %" PRId64 "\n", answer);

    ASSERT_EQ(3121910778619L, answer);
}

TEST_F(Day03Test, Part2Real) {
    FILE* const real = get_real_input(3);

    const int64_t answer = day03_part2(real, arena.get());
    printf("answer = %" PRId64 "\n", answer);
}
