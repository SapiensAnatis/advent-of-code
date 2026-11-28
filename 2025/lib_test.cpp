extern "C" {
#include "lib/hash_fns.h"
#include "lib/hash_map.h"
#include "lib/hash_set.h"
#include "lib/string.h"
#include "lib/string_split.h"
#include "lib/string_view.h"
}

#include "test_utils.hpp"
#include "gtest/gtest.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace {

class StringSplitIteratorTest : public ArenaTest<> {};
class HashMapTest : public ArenaTest<> {};
class HashSetTest : public ArenaTest<> {};
class StringTest : public ArenaTest<> {};

} // namespace

TEST_F(StringSplitIteratorTest, SplitsStrings) {
    struct StringSplitIterator iter =
        string_split_create("Hello world !", " ", STRING_SPLIT_DEFAULT);

    EXPECT_STREQ("Hello", string_view_to_string(&iter.current_segment, arena.get()));

    EXPECT_TRUE(string_split_move_next(&iter));
    EXPECT_STREQ("world", string_view_to_string(&iter.current_segment, arena.get()));

    EXPECT_TRUE(string_split_move_next(&iter));
    EXPECT_STREQ("!", string_view_to_string(&iter.current_segment, arena.get()));
}

TEST_F(StringSplitIteratorTest, RemovesEmptyEntries) {
    struct StringSplitIterator iter =
        string_split_create("Hello     world      ! ", " ", STRING_SPLIT_REMOVE_EMPTY_ENTRIES);

    EXPECT_STREQ("Hello", string_view_to_string(&iter.current_segment, arena.get()));

    EXPECT_TRUE(string_split_move_next(&iter));
    EXPECT_STREQ("world", string_view_to_string(&iter.current_segment, arena.get()));

    EXPECT_TRUE(string_split_move_next(&iter));
    EXPECT_STREQ("!", string_view_to_string(&iter.current_segment, arena.get()));

    EXPECT_FALSE(string_split_move_next(&iter));
}

TEST_F(HashMapTest, GetAndRetrieveValues) {
    struct HashMap hash_map =
        hash_map_create(sizeof(int32_t), sizeof(int32_t), hash_int32, equal_int32, arena.get());

    for (int32_t i = 0; i < 100; i++) {
        const int32_t key = i;
        const int32_t value = i + 1;

        const bool added = hash_map_try_add(&hash_map, &key, &value);
        ASSERT_TRUE(added);
    }

    // Separate loop: make sure we didn't lose anything during resizing

    for (int32_t i = 0; i < 100; i++) {
        const int32_t key = i;
        const int32_t expected_value = i + 1;
        int32_t value = 0;

        const bool retrieved = hash_map_try_get(&hash_map, &key, &value);
        ASSERT_TRUE(retrieved);

        ASSERT_EQ(expected_value, value);
    }
}

TEST_F(HashMapTest, EnsureCapacity) {
    struct HashMap hash_map =
        hash_map_create(sizeof(int32_t), sizeof(int32_t), hash_int32, equal_int32, arena.get());

    hash_map_ensure_capacity(&hash_map, 100);

    const size_t initial_bucket_len = hash_map.buckets_len;

    for (int32_t i = 0; i < 100; i++) {
        const int32_t key = i;
        const int32_t value = i + 1;

        const bool added = hash_map_try_add(&hash_map, &key, &value);
        ASSERT_TRUE(added);
    }

    ASSERT_EQ(initial_bucket_len, hash_map.buckets_len);
}

TEST_F(HashMapTest, IteratorIterates) {
    struct HashMap hash_map =
        hash_map_create(sizeof(int32_t), sizeof(int32_t), hash_int32, equal_int32, arena.get());

    for (int32_t i = 1; i < 101; i++) {
        const int32_t key = i;
        const int32_t value = i * 2;
        hash_map_try_add(&hash_map, &key, &value);
    }

    // Arithmetic series: S = n/2(2a + (n-1)d)
    // The hash map keys have n = 100, a = 1, d = 1, S = 5050
    // The hash map values have n = 100, a = 2, d = 2, S = 10100

    struct HashMapIterator iter = hash_map_iterator_create(&hash_map);
    int32_t key_sum = 0;
    int32_t value_sum = 0;
    int32_t iteration_count = 0;

    do {
        key_sum += *static_cast<int32_t*>(iter.current_key);
        value_sum += *static_cast<int32_t*>(iter.current_value);
        iteration_count += 1;
    } while (hash_map_iterator_move_next(&iter));

    ASSERT_EQ(5050, key_sum);
    ASSERT_EQ(10100, value_sum);
    ASSERT_EQ(100, iteration_count);
}

TEST_F(HashMapTest, ContainsKey) {
    struct HashMap hash_map =
        hash_map_create(sizeof(int32_t), sizeof(int32_t), hash_int32, equal_int32, arena.get());

    for (int32_t i = 0; i < 5; i++) {
        const int32_t key = i;
        hash_map_try_add(&hash_map, &key, &key);
    }

    static constexpr std::array keys = {0, 1, 2, 3, 4, 5};

    ASSERT_TRUE(hash_map_contains_key(&hash_map, &keys.at(0)));
    ASSERT_TRUE(hash_map_contains_key(&hash_map, &keys.at(1)));
    ASSERT_TRUE(hash_map_contains_key(&hash_map, &keys.at(2)));
    ASSERT_TRUE(hash_map_contains_key(&hash_map, &keys.at(3)));
    ASSERT_TRUE(hash_map_contains_key(&hash_map, &keys.at(4)));
    ASSERT_FALSE(hash_map_contains_key(&hash_map, &keys.at(5)));
}

TEST_F(HashMapTest, RemoveUpdatesSize) {
    struct HashMap hash_map =
        hash_map_create(sizeof(int32_t), sizeof(int32_t), hash_int32, equal_int32, arena.get());

    for (int32_t i = 0; i < 5; i++) {
        const int32_t key = i;
        hash_map_try_add(&hash_map, &key, &key);
    }

    static constexpr int32_t KEY_TO_REMOVE = 2;
    static constexpr int32_t MISSING_KEY = 10;

    ASSERT_TRUE(hash_map_try_remove(&hash_map, &KEY_TO_REMOVE));
    ASSERT_EQ(4, hash_map_size(&hash_map));
    ASSERT_FALSE(hash_map_contains_key(&hash_map, &KEY_TO_REMOVE));

    ASSERT_FALSE(hash_map_try_remove(&hash_map, &MISSING_KEY));
    ASSERT_EQ(4, hash_map_size(&hash_map));
}

TEST_F(StringTest, LengthExcludesNullTerminator) {
    struct String* string = string_create("Hello", arena.get());
    ASSERT_EQ(5, string_length(string));

    string_append(string, " world");
    ASSERT_EQ(11, string_length(string));

    const struct StringView view = string_to_string_view(string);
    ASSERT_EQ(11, view.length);
}

TEST_F(HashSetTest, AddValues) {
    struct HashSet hash_set =
        hash_set_create(sizeof(int32_t), hash_int32, equal_int32, arena.get());

    for (int32_t i = 0; i < 100; i++) {
        ASSERT_TRUE(hash_set_try_add(&hash_set, &i));
    }

    for (int32_t i = 0; i < 100; i++) {
        ASSERT_TRUE(hash_set_contains(&hash_set, &i));
    }

    ASSERT_EQ(100, hash_set_size(&hash_set));
}
