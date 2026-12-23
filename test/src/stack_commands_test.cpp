#include "stack_commands_test.hpp"

#include "gtest/gtest.h"

#include <cstdint>

TEST(stack_commands_test, stack16_validation_rules) {
	ucrate::stack16_command stack;

	EXPECT_FALSE(stack.is_valid());
	EXPECT_EQ(stack.size(), 0u);

	stack.add({ 0u, 18u, 1u, 0u, 0x34u, 0x12u });

	EXPECT_TRUE(stack.is_valid());
	EXPECT_EQ(stack.size(), 1u);

	stack.add({ 6u, 1u, 0u, 0u, 0u, 0u });

	EXPECT_FALSE(stack.is_valid());

	stack.clear();

	EXPECT_EQ(stack.size(), 0u);

	for (std::uint8_t i = 0; i < 15; ++i) {
		stack.add({ 0u, 1u, 0u, i, 0u, 0u });
	}

	EXPECT_TRUE(stack.is_valid());

	stack.add({ 0u, 1u, 0u, 0u, 0u, 0u });

	EXPECT_FALSE(stack.is_valid());
}

TEST(stack_commands_test, stack16_builds_execute_and_load_packets) {
	ucrate::stack16_command stack;
	stack.add({ 0u, 0u, 1u, 0u, 16u, 0u });
	stack.add({ 2u, 22u, 0u, 5u, 0xCDu, 0xABu });

	ASSERT_TRUE(stack.is_valid());

	ucrate::request exec_req = stack.build();

	ASSERT_EQ(exec_req.size(), 10u);
	EXPECT_EQ(exec_req.data()[0], 0x00u);
	EXPECT_EQ(exec_req.data()[1], 2u);

	EXPECT_EQ(exec_req.data()[2], 0u);
	EXPECT_EQ(exec_req.data()[3], 0x80u);
	EXPECT_EQ(exec_req.data()[4], 16u);
	EXPECT_EQ(exec_req.data()[5], 0u);

	EXPECT_EQ(exec_req.data()[6], 0b010'10110u);
	EXPECT_EQ(exec_req.data()[7], 5u);
	EXPECT_EQ(exec_req.data()[8], 0xCDu);
	EXPECT_EQ(exec_req.data()[9], 0xABu);

	ucrate::request ram_req = stack.build_load_ram();

	ASSERT_EQ(ram_req.size(), 10u);
	EXPECT_EQ(ram_req.data()[0], 0x1Bu);
	EXPECT_EQ(ram_req.data()[1], 2u);
}

TEST(stack_commands_test, stack24_validation_rules) {
	ucrate::stack24_command stack;

	EXPECT_FALSE(stack.is_valid());

	stack.add({ 0u, 0u, 1u, 0u, 0u, 0u, 0u });

	EXPECT_FALSE(stack.is_valid());

	stack.clear();

	for (std::uint8_t i = 0; i < 12; ++i) {
		stack.add({ 0u, 1u, 0u, i, 0u, 0u, 0u });
	}

	EXPECT_TRUE(stack.is_valid());

	stack.add({ 0u, 1u, 0u, 0u, 0u, 0u, 0u });

	EXPECT_FALSE(stack.is_valid());
}

TEST(stack_commands_test, stack24_builds_packet) {
	ucrate::stack24_command stack;
	stack.add({ 1u, 18u, 1u, 0u, 0x56u, 0x34u, 0x12u });
	stack.add({ 1u, 18u, 0u, 0u, 0x00u, 0x00u, 0x00u });

	ASSERT_TRUE(stack.is_valid());

	ucrate::request req = stack.build();

	ASSERT_EQ(req.size(), 12u);
	EXPECT_EQ(req.data()[0], 0x31u);
	EXPECT_EQ(req.data()[1], 2u);

	EXPECT_EQ(req.data()[2], 0b001'10010u);
	EXPECT_EQ(req.data()[3], 0x80u);
	EXPECT_EQ(req.data()[4], 0x56u);
	EXPECT_EQ(req.data()[5], 0x34u);
	EXPECT_EQ(req.data()[6], 0x12u);

	EXPECT_EQ(req.data()[7], 0b001'10010u);
	EXPECT_EQ(req.data()[8], 0x00u);
	EXPECT_EQ(req.data()[9], 0x00u);
	EXPECT_EQ(req.data()[10], 0x00u);
	EXPECT_EQ(req.data()[11], 0x00u);
}