#include "response_test.hpp"

#include "gtest/gtest.h"

#include <cstdint>
#include <vector>

TEST(response_test, default_constructor_initializes_zero_size) {
	ucrate::response res;

	EXPECT_EQ(res.size(), 0u);
	EXPECT_EQ(res.data(), nullptr);
	EXPECT_EQ(res.buffer().size(), 0u);
}

TEST(response_test, explicit_size_constructor_allocates_zeroed_buffer) {
	ucrate::response res(6);

	EXPECT_EQ(res.size(), 6u);
	EXPECT_NE(res.data(), nullptr);
	EXPECT_EQ(res.data(), res.buffer().data());
	EXPECT_EQ(res.buffer().size(), 6u);

	for (std::size_t i = 0; i < res.size(); ++i) {
		EXPECT_EQ(res.data()[i], 0u);
	}
}

TEST(response_test, const_accessors_return_valid_pointers_and_values) {
	ucrate::response res(1);

	res.data()[0] = 0xAAu;

	const ucrate::response& const_res = res;

	EXPECT_EQ(const_res.size(), 1u);
	EXPECT_EQ(const_res.data()[0], 0xAAu);
	EXPECT_EQ(const_res.buffer()[0], 0xAAu);
	EXPECT_EQ(const_res.data(), const_res.buffer().data());
}

TEST(response_test, resize_updates_packet_size) {
	ucrate::response res;

	res.resize(12);

	EXPECT_EQ(res.size(), 12u);
	EXPECT_NE(res.data(), nullptr);

	res.resize(0);

	EXPECT_EQ(res.size(), 0u);

	res.resize(64);

	EXPECT_EQ(res.size(), 64u);
}

TEST(response_test, data_and_buffer_share_same_memory) {
	ucrate::response res(4);

	res.data()[0] = 0x11u;
	res.data()[1] = 0x03u;
	res.data()[2] = 0xB2u;
	res.data()[3] = 0x07u;

	EXPECT_EQ(res.buffer()[0], 0x11u);
	EXPECT_EQ(res.buffer()[1], 0x03u);
	EXPECT_EQ(res.buffer()[2], 0xB2u);
	EXPECT_EQ(res.buffer()[3], 0x07u);

	res.buffer()[1] = 0xFFu;

	EXPECT_EQ(res.data()[1], 0xFFu);
}