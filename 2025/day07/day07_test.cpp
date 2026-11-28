extern "C" {
#include "day07/day07.h"
#include "lib/file.h"
}

#include "gtest/gtest.h"
#include "test_utils.hpp"

#include <cinttypes>
#include <cstdint>
#include <cstdio>

namespace {
class Day07Test : public ArenaTest<> {};
} // namespace

TEST_F(Day07Test, Part1Example) {
    FILE* const example = get_example_input(7);

    const int64_t answer = day07_part1(example, arena.get());
    printf("answer = %" PRIi64 "\n", answer);

    ASSERT_EQ(21, answer);
}

TEST_F(Day07Test, Part1Real) {
    FILE* const real = get_real_input(7);

    const int64_t answer = day07_part1(real, arena.get());
    printf("answer = %" PRIi64 "\n", answer);
}

TEST_F(Day07Test, Part2Example) {
    FILE* const example = get_example_input(7);

    const uint64_t answer = day07_part2(example, arena.get());
    printf("answer = %" PRIu64 "\n", answer);

    ASSERT_EQ(40, answer);
}

TEST_F(Day07Test, Part2Real) {
    FILE* const real = get_real_input(7);

    const uint64_t answer = day07_part2(real, arena.get());
    printf("answer = %" PRIu64 "\n", answer);
}
