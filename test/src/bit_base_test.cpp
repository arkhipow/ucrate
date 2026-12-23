#include "bit_base_test.hpp"

#include "gtest/gtest.h"

#include <array>
#include <string>
#include <vector>

std::uint8_t* testable_bit_base::data() const {
	return _data;
}

std::size_t testable_bit_base::bytes() const {
	return _bytes;
}

static_assert(ucrate::byte_buffer<std::vector<std::uint8_t>>);

static_assert(ucrate::byte_buffer<std::array<std::uint32_t, 4>>);

static_assert(!ucrate::byte_buffer<const std::vector<std::uint8_t>>);

static_assert(!ucrate::byte_buffer<std::vector<std::string>>);

static_assert(ucrate::byte_array<int>);

static_assert(!ucrate::byte_array<const int>);

static_assert(!ucrate::byte_array<std::string>);

TEST(bit_base_test, default_constructor_initializes_null_and_zero) {
    testable_bit_base base;

    EXPECT_EQ(base.data(), nullptr);
    EXPECT_EQ(base.bytes(), 0u);
}

TEST(bit_base_test, bind_vector_container) {
    std::vector<std::uint32_t> vec = { 10, 20, 30 };

    testable_bit_base base;
    base.bind(vec);

    EXPECT_EQ(base.data(), reinterpret_cast<std::uint8_t*>(vec.data()));
    EXPECT_EQ(base.bytes(), 3 * sizeof(std::uint32_t));
}

TEST(bit_base_test, bind_empty_container) {
    std::vector<std::uint8_t> empty_vec;

    testable_bit_base base;
    base.bind(empty_vec);

    EXPECT_EQ(base.bytes(), 0u);
}

TEST(bit_base_test, bind_std_array_container) {
    std::array<std::uint16_t, 5> arr = { 1, 2, 3, 4, 5 };

    testable_bit_base base;
    base.bind(arr);

    EXPECT_EQ(base.data(), reinterpret_cast<std::uint8_t*>(arr.data()));
    EXPECT_EQ(base.bytes(), 5 * sizeof(std::uint16_t));
}

TEST(bit_base_test, bind_raw_array) {
    std::uint64_t raw_arr[] = { 100, 200, 300, 400 };

    testable_bit_base base;
    base.bind(raw_arr);

    EXPECT_EQ(base.data(), reinterpret_cast<std::uint8_t*>(raw_arr));
    EXPECT_EQ(base.bytes(), 4 * sizeof(std::uint64_t));
}

TEST(bit_base_test, rebind_updates_pointer_and_size) {
    std::uint8_t first[] = { 1, 2 };
    std::uint32_t second[] = { 10, 20, 30 };

    testable_bit_base base;
    base.bind(first);

    ASSERT_EQ(base.bytes(), 2u);

    base.bind(second);
    
    EXPECT_EQ(base.data(), reinterpret_cast<std::uint8_t*>(second));
    EXPECT_EQ(base.bytes(), 3 * sizeof(std::uint32_t));
}