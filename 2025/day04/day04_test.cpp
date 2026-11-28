extern "C" {
#include "day04/day04.h"
#include "lib/file.h"
}

#include "gtest/gtest.h"
#include "test_utils.hpp"

#include <cstdint>
#include <cstdio>

namespace {
class Day04Test : public ArenaTest<> {};
} // namespace

TEST_F(Day04Test, Part1Example) {
    FILE* const example = get_example_input(4);

    const int32_t answer = day04_part1(example, arena.get());
    printf("answer = %d\n", answer);

    ASSERT_EQ(13, answer);
}

TEST_F(Day04Test, Part1Real) {
    FILE* const real = get_real_input(4);

    const int32_t answer = day04_part1(real, arena.get());
    printf("answer = %d\n", answer);
}

TEST_F(Day04Test, Part2Example) {
    FILE* const example = get_example_input(4);

    const int32_t answer = day04_part2(example, arena.get());
    printf("answer = %d\n", answer);

    ASSERT_EQ(43, answer);
}

TEST_F(Day04Test, Part2Real) {
    FILE* const real = get_real_input(4);

    const int32_t answer = day04_part2(real, arena.get());
    printf("answer = %d\n", answer);
}
