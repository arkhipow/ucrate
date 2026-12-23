#include "bit_in_test.hpp"

#include "gtest/gtest.h"

#include <array>

TEST(bit_in_test, default_constructor_initializes_zero_pos) {
	ucrate::bit_in reader;

	EXPECT_EQ(reader.read_pos(), 0u);
}

TEST(bit_in_test, read_single_bits_msb_first) {
	std::uint8_t data[] = { 0b1011'0010 };

	ucrate::bit_in reader;
	reader.bind(data);

	EXPECT_EQ(reader.get<1>(), 1u);
	EXPECT_EQ(reader.get<1>(), 0u);
	EXPECT_EQ(reader.get<1>(), 1u);
	EXPECT_EQ(reader.get<1>(), 1u);
	EXPECT_EQ(reader.get<1>(), 0u);
	EXPECT_EQ(reader.get<1>(), 0u);
	EXPECT_EQ(reader.get<1>(), 1u);
	EXPECT_EQ(reader.get<1>(), 0u);
	EXPECT_EQ(reader.read_pos(), 8u);
}

TEST(bit_in_test, read_unaligned_chunks_across_byte_boundary) {
	std::uint8_t data[] = { 0b110'10110, 0b1001'1100 };

	ucrate::bit_in reader;
	reader.bind(data);

	EXPECT_EQ(reader.get<3>(), 0b0000'0110u);
	EXPECT_EQ(reader.read_pos(), 3u);

	EXPECT_EQ(reader.get<7>(), 0b0101'1010u);
	EXPECT_EQ(reader.read_pos(), 10u);

	EXPECT_EQ(reader.get<6>(), 0b0001'1100u);
	EXPECT_EQ(reader.read_pos(), 16u);
}

TEST(bit_in_test, read_multi_byte_types) {
	std::uint8_t data[] = { 0x12, 0x34, 0x56, 0x78 };

	ucrate::bit_in reader;
	reader.bind(data);

	EXPECT_EQ((reader.get<16, std::uint16_t>()), 0x1234u);
	EXPECT_EQ(reader.read_pos(), 16u);

	EXPECT_EQ((reader.get<16, std::uint16_t>()), 0x5678u);
	EXPECT_EQ(reader.read_pos(), 32u);

	reader.reset_read();

	EXPECT_EQ((reader.get<32, std::uint32_t>()), 0x12345678u);
	EXPECT_EQ(reader.read_pos(), 32u);
}

TEST(bit_in_test, read_full_64_bit_value) {
	std::uint8_t data[] = { 0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF };

	ucrate::bit_in reader;
	reader.bind(data);

	EXPECT_EQ((reader.get<64, std::uint64_t>()), 0x0123456789ABCDEFull);
	EXPECT_EQ(reader.read_pos(), 64u);
}

TEST(bit_in_test, read_signed_type) {
	std::uint8_t data[] = { 0b1010'0000 };

	ucrate::bit_in reader;
	reader.bind(data);

	EXPECT_EQ((reader.get<4, std::int8_t>()), 0b0000'1010);
	EXPECT_EQ(reader.read_pos(), 4u);
}

TEST(bit_in_test, reset_read_restores_position) {
	std::uint8_t data[] = { 0xAA, 0x55 };

	ucrate::bit_in reader;
	reader.bind(data);

	EXPECT_EQ(reader.get<8>(), 0xAAu);
	EXPECT_EQ(reader.read_pos(), 8u);

	reader.reset_read();

	EXPECT_EQ(reader.read_pos(), 0u);
	EXPECT_EQ(reader.get<8>(), 0xAAu);
}

TEST(bit_in_test, read_beyond_buffer_stops_at_end) {
	std::uint8_t data[] = { 0b1111'0000 };

	ucrate::bit_in reader;
	reader.bind(data);

	EXPECT_EQ(reader.get<4>(), 0b0000'1111u);
	EXPECT_EQ((reader.get<8, std::uint16_t>()), 0u);
	EXPECT_EQ(reader.read_pos(), 8u);
}

TEST(bit_in_test, read_from_empty_or_unbound_buffer_returns_zero) {
	ucrate::bit_in reader;

	EXPECT_EQ(reader.get<8>(), 0u);
	EXPECT_EQ(reader.read_pos(), 0u);

	std::array<std::uint8_t, 0> empty_arr;

	reader.bind(empty_arr);

	EXPECT_EQ(reader.get<4>(), 0u);
	EXPECT_EQ(reader.read_pos(), 0u);
}