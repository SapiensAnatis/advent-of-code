extern "C" {
#include "day06/day06.h"
#include "lib/file.h"
}

#include "gtest/gtest.h"
#include "test_utils.hpp"

#include <cinttypes>
#include <cstdint>
#include <cstdio>

namespace {
class Day06Test : public ArenaTest<> {};
} // namespace

TEST_F(Day06Test, Part1Example) {
    FILE* const example = get_example_input(6);

    const int64_t answer = day06_part1(example, arena.get());
    printf("answer = %" PRIi64 "\n", answer);

    ASSERT_EQ(4277556, answer);
}

TEST_F(Day06Test, Part1Real) {
    FILE* const real = get_real_input(6);

    const int64_t answer = day06_part1(real, arena.get());
    printf("answer = %" PRIi64 "\n", answer);
}

TEST_F(Day06Test, Part2Example) {
    FILE* const example = get_example_input(6);

    const int64_t answer = day06_part2(example, arena.get());
    printf("answer = %" PRIi64 "\n", answer);

    ASSERT_EQ(3263827, answer);
}

TEST_F(Day06Test, Part2Real) {
    FILE* const real = get_real_input(6);

    const int64_t answer = day06_part2(real, arena.get());
    printf("answer = %" PRIi64 "\n", answer);
}
