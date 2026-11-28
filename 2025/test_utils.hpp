#ifndef AOC2025_TEST_UTILS_H
#define AOC2025_TEST_UTILS_H

extern "C" {
#include "lib/arena.h"
}

#include <gtest/gtest.h>
#include <memory>

static constexpr size_t ARENA_SIZE_1_MIB = 1024 * 1024;

template <size_t Size = ARENA_SIZE_1_MIB> class ArenaTest : public ::testing::Test {
  protected:
    struct ArenaDeleter {
        void operator()(void* ptr) { arena_free(static_cast<struct Arena*>(ptr)); }
    };

    using ArenaPtr = std::unique_ptr<Arena, ArenaDeleter>;
    ArenaPtr arena = ArenaPtr(arena_create(Size));
};

#endif // AOC2025_TEST_UTILS_H
