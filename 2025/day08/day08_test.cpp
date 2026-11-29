extern "C" {
#include "day08/day08.h"
#include "lib/file.h"
}

#include "test_utils.hpp"
#include "gtest/gtest.h"

#include <cstdint>
#include <cinttypes>
#include <cstdio>

namespace {
static constexpr size_t Day08ArenaSize = 32ul * 1024 * 1024;
class Day08Test : public ArenaTest<Day08ArenaSize> {};
} // namespace

TEST_F(Day08Test, Part1Example) {
    FILE* const example = get_example_input(8);

    const uint32_t answer = day08_part1(example, true, arena.get());
    printf("answer = %d\n", answer);

    ASSERT_EQ(40, answer);
}

TEST_F(Day08Test, Part1Real) {
    FILE* const real = get_real_input(8);

    const uint32_t answer = day08_part1(real, false, arena.get());
    printf("answer = %d\n", answer);
}

TEST_F(Day08Test, Part2Example) {
    FILE* const example = get_example_input(8);

    const uint32_t answer = day08_part2(example, arena.get());
    printf("answer = %d\n", answer);

    ASSERT_EQ(25272, answer);
}

TEST_F(Day08Test, Part2Real) {
    FILE* const real = get_real_input(8);

    const uint64_t answer = day08_part2(real, arena.get());
    printf("answer = %" PRId64 "\n", answer);
}
