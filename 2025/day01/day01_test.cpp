extern "C" {
#include "day01/day01.h"
#include "lib/file.h"
}

#include "test_utils.hpp"
#include "gtest/gtest.h"

#include <cstdint>
#include <cstdio>

namespace {
class Day01Test : public ArenaTest<> {};
} // namespace

TEST_F(Day01Test, Part1Example) {
    FILE* example = get_example_input(1);

    const int32_t dial_zero_counter = day01_part1(example);
    printf("answer = %d\n", dial_zero_counter);

    ASSERT_EQ(3, dial_zero_counter);
}

TEST_F(Day01Test, Part1Real) {
    FILE* real = get_real_input(1);

    const int32_t dial_zero_counter = day01_part1(real);
    printf("answer = %d\n", dial_zero_counter);
}

TEST_F(Day01Test, Part2Example) {
    FILE* example = get_example_input(1);

    const int32_t dial_zero_counter = day01_part2(example);
    printf("answer = %d\n", dial_zero_counter);

    ASSERT_EQ(6, dial_zero_counter);
}

TEST_F(Day01Test, Part2Real) {
    FILE* real = get_real_input(1);

    const int32_t dial_zero_counter = day01_part2(real);
    printf("answer = %d\n", dial_zero_counter);
}
