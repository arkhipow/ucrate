#include "bit_out_test.hpp"

#include "gtest/gtest.h"

#include <array>
#include <cstdint>

TEST(bit_out_test, default_constructor_initializes_zero_pos) {
	ucrate::bit_out writer;

	EXPECT_EQ(writer.write_pos(), 0u);
}

TEST(bit_out_test, write_single_bits_msb_first) {
	std::uint8_t data[] = { 0 };

	ucrate::bit_out writer;
	writer.bind(data);

	writer.add<1>(1)
		.add<1>(0)
		.add<1>(1)
		.add<1>(1)
		.add<1>(0)
		.add<1>(0)
		.add<1>(1)
		.add<1>(0);

	EXPECT_EQ(writer.write_pos(), 8u);
	EXPECT_EQ(data[0], 0b1011'0010u);
}

TEST(bit_out_test, write_unaligned_chunks_across_byte_boundary) {
	std::uint8_t data[] = { 0, 0 };

	ucrate::bit_out writer;
	writer.bind(data);

	writer.add<3>(0b0000'0110u);

	EXPECT_EQ(writer.write_pos(), 3u);

	writer.add<7>(0b0101'1010u);

	EXPECT_EQ(writer.write_pos(), 10u);

	writer.add<6>(0b0001'1100u);

	EXPECT_EQ(writer.write_pos(), 16u);
	EXPECT_EQ(data[0], 0b110'10110u);
	EXPECT_EQ(data[1], 0b1001'1100u);
}

TEST(bit_out_test, write_overwrites_existing_ones_with_zeros) {
	std::uint8_t data[] = { 0b1111'1111 };

	ucrate::bit_out writer;
	writer.bind(data);

	writer.add<4>(0b0000'0101u);

	EXPECT_EQ(writer.write_pos(), 4u);
	EXPECT_EQ(data[0], 0b0101'1111u);
}

TEST(bit_out_test, write_multi_byte_types) {
	std::uint8_t data[] = { 0, 0, 0, 0 };

	ucrate::bit_out writer;
	writer.bind(data);

	writer.add<16, std::uint16_t>(0x1234u);

	EXPECT_EQ(writer.write_pos(), 16u);

	writer.add<16, std::uint16_t>(0x5678u);

	EXPECT_EQ(writer.write_pos(), 32u);
	EXPECT_EQ(data[0], 0x12u);
	EXPECT_EQ(data[1], 0x34u);
	EXPECT_EQ(data[2], 0x56u);
	EXPECT_EQ(data[3], 0x78u);

	writer.reset_write();

	writer.add<32, std::uint32_t>(0x89ABCDEFu);

	EXPECT_EQ(writer.write_pos(), 32u);
	EXPECT_EQ(data[0], 0x89u);
	EXPECT_EQ(data[1], 0xABu);
	EXPECT_EQ(data[2], 0xCDu);
	EXPECT_EQ(data[3], 0xEFu);
}

TEST(bit_out_test, write_full_64_bit_value) {
	std::uint8_t data[] = { 0, 0, 0, 0, 0, 0, 0, 0 };

	ucrate::bit_out writer;
	writer.bind(data);

	writer.add<64, std::uint64_t>(0x0123456789ABCDEFull);

	EXPECT_EQ(writer.write_pos(), 64u);
	EXPECT_EQ(data[0], 0x01u);
	EXPECT_EQ(data[1], 0x23u);
	EXPECT_EQ(data[2], 0x45u);
	EXPECT_EQ(data[3], 0x67u);
	EXPECT_EQ(data[4], 0x89u);
	EXPECT_EQ(data[5], 0xABu);
	EXPECT_EQ(data[6], 0xCDu);
	EXPECT_EQ(data[7], 0xEFu);
}

TEST(bit_out_test, write_signed_type) {
	std::uint8_t data[] = { 0 };

	ucrate::bit_out writer;
	writer.bind(data);

	writer.add<4, std::int8_t>(0b0000'1010);

	EXPECT_EQ(writer.write_pos(), 4u);
	EXPECT_EQ(data[0], 0b1010'0000u);
}

TEST(bit_out_test, reset_write_restores_position) {
	std::uint8_t data[] = { 0, 0 };

	ucrate::bit_out writer;
	writer.bind(data);

	writer.add<8>(0xAAu);

	EXPECT_EQ(writer.write_pos(), 8u);
	EXPECT_EQ(data[0], 0xAAu);

	writer.reset_write();

	EXPECT_EQ(writer.write_pos(), 0u);

	writer.add<8>(0x55u);

	EXPECT_EQ(writer.write_pos(), 8u);
	EXPECT_EQ(data[0], 0x55u);
	EXPECT_EQ(data[1], 0x00u);
}

TEST(bit_out_test, write_beyond_buffer_stops_at_end) {
	std::uint8_t data[] = { 0 };

	ucrate::bit_out writer;
	writer.bind(data);

	writer.add<4>(0b0000'1010u);
	writer.add<8, std::uint16_t>(0b1111'0000u);

	EXPECT_EQ(writer.write_pos(), 8u);
	EXPECT_EQ(data[0], 0b1010'1111u);
}

TEST(bit_out_test, write_to_empty_or_unbound_buffer_does_nothing) {
	ucrate::bit_out writer;

	writer.add<8>(0xFFu);

	EXPECT_EQ(writer.write_pos(), 0u);

	std::array<std::uint8_t, 0> empty_arr;

	writer.bind(empty_arr);

	writer.add<4>(0x0Fu);

	EXPECT_EQ(writer.write_pos(), 0u);
}