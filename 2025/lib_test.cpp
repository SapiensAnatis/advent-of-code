extern "C" {
#include "lib/file.h"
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
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>

namespace {

class StringSplitIteratorTest : public ArenaTest<> {};
class HashMapTest : public ArenaTest<> {};
class HashSetTest : public ArenaTest<> {};
class StringTest : public ArenaTest<> {};

DECLARE_HASH_MAP(Int32ToInt32, int32_t, int32_t, hash_int32, equal_int32)
DECLARE_HASH_SET(Int32, int32_t, hash_int32, equal_int32)

} // namespace

TEST(FileTest, ReadLine) {
    struct FileDeleter {
        void operator()(FILE* file) const {
            fclose(file); // NOLINT(cppcoreguidelines-owning-memory)
        }
    };

    const auto file = std::unique_ptr<FILE, FileDeleter>(tmpfile());
    ASSERT_TRUE(file);

    fputs("Line 1\nLine 2\n", file.get());

    // Test internal buffering
    static constexpr size_t LONG_STRING_LENGTH = 250;
    std::string long_string(LONG_STRING_LENGTH, 'a');
    fputs(long_string.data(), file.get());
    fputs("\n", file.get());

    fputs("No trailing newline", file.get());
    rewind(file.get());

    std::array<char, 255> buffer{};
    buffer.fill('x'); // Do not grant misbehaving functions free null terminators

    EXPECT_TRUE(read_line(file.get(), buffer.data(), buffer.size()));
    EXPECT_STREQ(buffer.data(), "Line 1");
    EXPECT_TRUE(read_line(file.get(), buffer.data(), buffer.size()));
    EXPECT_STREQ(buffer.data(), "Line 2");
    EXPECT_TRUE(read_line(file.get(), buffer.data(), buffer.size()));
    EXPECT_STREQ(buffer.data(), long_string.data());
    EXPECT_TRUE(read_line(file.get(), buffer.data(), buffer.size()));
    EXPECT_STREQ(buffer.data(), "No trailing newline");
    EXPECT_FALSE(read_line(file.get(), buffer.data(), buffer.size()));
    EXPECT_STREQ(buffer.data(), "No trailing newline");
}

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
    struct Int32ToInt32HashMap hash_map = Int32ToInt32_hash_map_create(arena.get());

    for (int32_t i = 0; i < 100; i++) {
        const int32_t key = i;
        const int32_t value = i + 1;

        const bool added = Int32ToInt32_hash_map_try_add(&hash_map, &key, &value);
        ASSERT_TRUE(added);
    }

    // Separate loop: make sure we didn't lose anything during resizing

    for (int32_t i = 0; i < 100; i++) {
        const int32_t key = i;
        const int32_t expected_value = i + 1;
        int32_t value = 0;

        const bool retrieved = Int32ToInt32_hash_map_try_get(&hash_map, &key, &value);
        ASSERT_TRUE(retrieved);

        ASSERT_EQ(expected_value, value);
    }
}

TEST_F(HashMapTest, EnsureCapacity) {
    struct Int32ToInt32HashMap hash_map = Int32ToInt32_hash_map_create(arena.get());

    Int32ToInt32_hash_map_ensure_capacity(&hash_map, 100);

    const size_t initial_bucket_len = hash_map.inner.buckets_len;

    for (int32_t i = 0; i < 100; i++) {
        const int32_t key = i;
        const int32_t value = i + 1;

        const bool added = Int32ToInt32_hash_map_try_add(&hash_map, &key, &value);
        ASSERT_TRUE(added);
    }

    ASSERT_EQ(initial_bucket_len, hash_map.inner.buckets_len);
}

TEST_F(HashMapTest, IteratorIterates) {
    struct Int32ToInt32HashMap hash_map = Int32ToInt32_hash_map_create(arena.get());

    for (int32_t i = 1; i < 101; i++) {
        const int32_t key = i;
        const int32_t value = i * 2;
        Int32ToInt32_hash_map_try_add(&hash_map, &key, &value);
    }

    // Arithmetic series: S = n/2(2a + (n-1)d)
    // The hash map keys have n = 100, a = 1, d = 1, S = 5050
    // The hash map values have n = 100, a = 2, d = 2, S = 10100

    struct Int32ToInt32HashMapIterator iter = Int32ToInt32_hash_map_iterator_create(&hash_map);
    int32_t key_sum = 0;
    int32_t value_sum = 0;
    int32_t iteration_count = 0;

    do {
        key_sum += *iter.current_key;
        value_sum += *iter.current_value;
        iteration_count += 1;
    } while (Int32ToInt32_hash_map_iterator_move_next(&iter));

    ASSERT_EQ(5050, key_sum);
    ASSERT_EQ(10100, value_sum);
    ASSERT_EQ(100, iteration_count);
}

TEST_F(HashMapTest, ContainsKey) {
    struct Int32ToInt32HashMap hash_map = Int32ToInt32_hash_map_create(arena.get());

    for (int32_t i = 0; i < 5; i++) {
        const int32_t key = i;
        Int32ToInt32_hash_map_try_add(&hash_map, &key, &key);
    }

    static constexpr std::array keys = {0, 1, 2, 3, 4, 5};

    ASSERT_TRUE(Int32ToInt32_hash_map_contains_key(&hash_map, &keys.at(0)));
    ASSERT_TRUE(Int32ToInt32_hash_map_contains_key(&hash_map, &keys.at(1)));
    ASSERT_TRUE(Int32ToInt32_hash_map_contains_key(&hash_map, &keys.at(2)));
    ASSERT_TRUE(Int32ToInt32_hash_map_contains_key(&hash_map, &keys.at(3)));
    ASSERT_TRUE(Int32ToInt32_hash_map_contains_key(&hash_map, &keys.at(4)));
    ASSERT_FALSE(Int32ToInt32_hash_map_contains_key(&hash_map, &keys.at(5)));
}

TEST_F(HashMapTest, RemoveUpdatesSize) {
    struct Int32ToInt32HashMap hash_map = Int32ToInt32_hash_map_create(arena.get());

    for (int32_t i = 0; i < 5; i++) {
        const int32_t key = i;
        Int32ToInt32_hash_map_try_add(&hash_map, &key, &key);
    }

    static constexpr int32_t KEY_TO_REMOVE = 2;
    static constexpr int32_t MISSING_KEY = 10;

    ASSERT_TRUE(Int32ToInt32_hash_map_try_remove(&hash_map, &KEY_TO_REMOVE));
    ASSERT_EQ(4, Int32ToInt32_hash_map_size(&hash_map));
    ASSERT_FALSE(Int32ToInt32_hash_map_contains_key(&hash_map, &KEY_TO_REMOVE));

    ASSERT_FALSE(Int32ToInt32_hash_map_try_remove(&hash_map, &MISSING_KEY));
    ASSERT_EQ(4, Int32ToInt32_hash_map_size(&hash_map));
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
    struct Int32HashSet hash_set = Int32_hash_set_create(arena.get());

    for (int32_t i = 0; i < 100; i++) {
        ASSERT_TRUE(Int32_hash_set_try_add(&hash_set, &i));
    }

    for (int32_t i = 0; i < 100; i++) {
        ASSERT_TRUE(Int32_hash_set_contains(&hash_set, &i));
    }

    ASSERT_EQ(100, Int32_hash_set_size(&hash_set));
}

TEST_F(HashSetTest, IteratorIterates) {
    struct Int32HashSet hash_set = Int32_hash_set_create(arena.get());

    for (int32_t i = 1; i < 101; i++) {
        Int32_hash_set_try_add(&hash_set, &i);
    }

    struct Int32HashSetIterator iter = Int32_hash_set_iterator_create(&hash_set);
    int32_t sum = 0;
    int32_t iteration_count = 0;

    do {
        sum += *iter.current_value;
        iteration_count += 1;
    } while (Int32_hash_set_iterator_move_next(&iter));

    ASSERT_EQ(5050, sum);
    ASSERT_EQ(100, iteration_count);
}
