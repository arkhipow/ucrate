#include "bit_stream_test.hpp"

#include "gtest/gtest.h"

#include <array>
#include <cstdint>
#include <vector>

TEST(bit_stream_test, default_constructor_initializes_zero_positions) {
	ucrate::bit_stream stream;

	EXPECT_EQ(stream.read_pos(), 0u);
	EXPECT_EQ(stream.write_pos(), 0u);
}

TEST(bit_stream_test, container_constructor_binds_and_allows_read_write) {
	std::vector<std::uint8_t> vec = { 0, 0 };

	ucrate::bit_stream stream(vec);

	EXPECT_EQ(stream.read_pos(), 0u);
	EXPECT_EQ(stream.write_pos(), 0u);

	stream.add<8>(0xABu).add<8>(0xCDu);

	EXPECT_EQ(stream.write_pos(), 16u);
	EXPECT_EQ(stream.read_pos(), 0u);
	EXPECT_EQ(stream.get<8>(), 0xABu);
	EXPECT_EQ(stream.get<8>(), 0xCDu);
	EXPECT_EQ(stream.read_pos(), 16u);
}

TEST(bit_stream_test, raw_array_constructor_binds_and_allows_read_write) {
	std::uint8_t data[] = { 0, 0 };

	ucrate::bit_stream stream(data);

	EXPECT_EQ(stream.read_pos(), 0u);
	EXPECT_EQ(stream.write_pos(), 0u);

	stream.add<12>(0xABC);

	EXPECT_EQ(stream.write_pos(), 12u);
	EXPECT_EQ((stream.get<12, std::uint16_t>()), 0xABCu);
	EXPECT_EQ(stream.read_pos(), 12u);
}

TEST(bit_stream_test, view_container_creates_bound_stream) {
	std::array<std::uint8_t, 2> arr = { 0x12u, 0x34u };

	ucrate::bit_stream stream = ucrate::bit_stream::view(arr);

	EXPECT_EQ(stream.read_pos(), 0u);
	EXPECT_EQ(stream.write_pos(), 0u);
	EXPECT_EQ(stream.get<8>(), 0x12u);

	stream.add<8>(0xFFu);

	EXPECT_EQ(arr[0], 0xFFu);
	EXPECT_EQ(stream.get<8>(), 0x34u);
}

TEST(bit_stream_test, view_raw_array_creates_bound_stream) {
	std::uint8_t data[] = { 0b1010'0101 };

	ucrate::bit_stream stream = ucrate::bit_stream::view(data);

	EXPECT_EQ(stream.read_pos(), 0u);
	EXPECT_EQ(stream.write_pos(), 0u);
	EXPECT_EQ(stream.get<4>(), 0b0000'1010u);

	stream.add<4>(0b0000'1111u);

	EXPECT_EQ(data[0], 0b1111'0101u);
}

TEST(bit_stream_test, bind_container_resets_read_and_write_positions) {
	std::vector<std::uint8_t> first = { 0x11u, 0x22u };
	std::vector<std::uint8_t> second = { 0x33u, 0x44u };

	ucrate::bit_stream stream(first);

	stream.add<8>(0xAAu);

	EXPECT_EQ(stream.get<8>(), 0xAAu);
	ASSERT_EQ(stream.write_pos(), 8u);
	ASSERT_EQ(stream.read_pos(), 8u);

	stream.bind(second);

	EXPECT_EQ(stream.write_pos(), 0u);
	EXPECT_EQ(stream.read_pos(), 0u);
	EXPECT_EQ(stream.get<8>(), 0x33u);
}

TEST(bit_stream_test, bind_raw_array_resets_read_and_write_positions) {
	std::uint8_t first[] = { 0x11u };
	std::uint8_t second[] = { 0x22u };

	ucrate::bit_stream stream(first);

	stream.add<4>(0x0Fu);
	
	EXPECT_EQ(stream.get<4>(), 0x0Fu);
	ASSERT_EQ(stream.write_pos(), 4u);
	ASSERT_EQ(stream.read_pos(), 4u);

	stream.bind(second);

	EXPECT_EQ(stream.write_pos(), 0u);
	EXPECT_EQ(stream.read_pos(), 0u);
	EXPECT_EQ(stream.get<8>(), 0x22u);
}

TEST(bit_stream_test, add_returns_bit_stream_reference_for_chaining) {
	std::uint8_t data[] = { 0, 0 };

	ucrate::bit_stream stream(data);

	stream.add<3>(0b0000'0101u)
		.add<5>(0b0001'1010u)
		.add<8>(0x7Fu);

	EXPECT_EQ(stream.write_pos(), 16u);
	EXPECT_EQ(stream.get<3>(), 0b0000'0101u);
	EXPECT_EQ(stream.get<5>(), 0b0001'1010u);
	EXPECT_EQ(stream.get<8>(), 0x7Fu);
	EXPECT_EQ(stream.read_pos(), 16u);
}