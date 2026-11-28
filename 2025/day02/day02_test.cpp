extern "C" {
#include "day02/day02.h"
#include "lib/file.h"
}

#include "gtest/gtest.h"
#include "test_utils.hpp"

#include <cinttypes>
#include <cstdint>
#include <cstdio>

namespace {
class Day02Test : public ArenaTest<> {};
} // namespace

TEST_F(Day02Test, Part1Example) {
    FILE* const example = get_example_input(2);

    const int64_t result = day02_part1(example, arena.get());
    printf("answer = %" PRId64 "\n", result);

    ASSERT_EQ(1227775554L, result);
}

TEST_F(Day02Test, Part1Real) {
    FILE* const real = get_real_input(2);

    const int64_t result = day02_part1(real, arena.get());
    printf("answer = %" PRId64 "\n", result);
}

TEST_F(Day02Test, Part2Example) {
    FILE* const example = get_example_input(2);

    const int64_t result = day02_part2(example, arena.get());
    printf("answer = %" PRId64 "\n", result);

    ASSERT_EQ(4174379265, result);
}

TEST_F(Day02Test, Part2Real) {
    FILE* const real = get_real_input(2);

    const int64_t result = day02_part2(real, arena.get());
    printf("answer = %" PRId64 "\n", result);
}
