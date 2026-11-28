extern "C" {
#include "day05/day05.h"
#include "lib/file.h"
}

#include "gtest/gtest.h"
#include "test_utils.hpp"

#include <cinttypes>
#include <cstdint>
#include <cstdio>

namespace {
class Day05Test : public ArenaTest<> {};
} // namespace

TEST_F(Day05Test, Part1Example) {
    FILE* const example = get_example_input(5);

    const int32_t answer = day05_part1(example, arena.get());
    printf("answer = %d\n", answer);

    ASSERT_EQ(3, answer);
}

TEST_F(Day05Test, Part1Real) {
    FILE* const real = get_real_input(5);

    const int32_t answer = day05_part1(real, arena.get());
    printf("answer = %d\n", answer);
}

TEST_F(Day05Test, Part2Example) {
    FILE* const example = get_example_input(5);

    const int64_t answer = day05_part2(example, arena.get());
    printf("answer = %" PRId64 "\n", answer);

    ASSERT_EQ(14, answer);
}

TEST_F(Day05Test, Part2Real) {
    FILE* const real = get_real_input(5);

    const int64_t answer = day05_part2(real, arena.get());
    printf("answer = %" PRId64 "\n", answer);
}
