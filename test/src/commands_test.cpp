#include "commands_test.hpp"

#include "gtest/gtest.h"

#include <cstdint>

TEST(commands_test, set_serial_command_validates_and_builds) {
	ucrate::set_serial_command cmd;
	cmd.serial_number = 0x42u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 2u);
	EXPECT_EQ(res.data()[0], 0x01u);
	EXPECT_EQ(res.data()[1], 0x42u);
}

TEST(commands_test, blink_led_command_validates_and_builds) {
	ucrate::blink_led_command invalid_cmd;
	invalid_cmd.channel_mask = 0x40u;

	EXPECT_FALSE(invalid_cmd.is_valid());

	ucrate::blink_led_command cmd;
	cmd.channel_mask = 0b0010'0101u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 2u);
	EXPECT_EQ(res.data()[0], 0x02u);
	EXPECT_EQ(res.data()[1], 0b0010'0101u);
}

TEST(commands_test, block_read_command_validates_and_builds) {
	ucrate::block_read_command zero_cmd;
	zero_cmd.size_byte0 = 0u;
	zero_cmd.size_byte1 = 0u;
	zero_cmd.size_byte2 = 0u;
	zero_cmd.size_byte3 = 0u;

	EXPECT_FALSE(zero_cmd.is_valid());

	ucrate::block_read_command cmd;
	cmd.size_byte0 = 0xA0u;
	cmd.size_byte1 = 0x0Fu;
	cmd.size_byte2 = 0x00u;
	cmd.size_byte3 = 0x00u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 6u);
	EXPECT_EQ(res.data()[0], 0x05u);
	EXPECT_EQ(res.data()[1], 0xA0u);
	EXPECT_EQ(res.data()[2], 0x0Fu);
	EXPECT_EQ(res.data()[3], 0x00u);
	EXPECT_EQ(res.data()[4], 0x00u);
	EXPECT_EQ(res.data()[5], 0x00u);
}

TEST(commands_test, controller_command_validates_boundaries) {
	ucrate::controller_command cmd;
	cmd.operation_code = 3u;
	cmd.channel = 0u;
	cmd.station = 1u;
	cmd.subaddress = 0u;
	cmd.data_low = 0u;
	cmd.data_high = 0u;

	EXPECT_TRUE(cmd.is_valid());

	cmd.operation_code = 9u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.operation_code = 3u;

	cmd.channel = 6u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.channel = 0u;

	cmd.station = 24u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.station = 1u;

	cmd.subaddress = 16u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.subaddress = 0u;

	cmd.operation_code = 2u;
	cmd.data_high = 0x01u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.data_high = 0x00u;

	EXPECT_TRUE(cmd.is_valid());
}

TEST(commands_test, controller_command_builds_packet) {
	ucrate::controller_command cmd;
	cmd.operation_code = 3u;
	cmd.channel = 5u;
	cmd.station = 18u;
	cmd.subaddress = 7u;
	cmd.data_low = 0xCDu;
	cmd.data_high = 0xABu;

	ASSERT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 6u);
	EXPECT_EQ(res.data()[0], 0x11u);
	EXPECT_EQ(res.data()[1], 0x03u);
	EXPECT_EQ(res.data()[2], 0b101'10010u);
	EXPECT_EQ(res.data()[3], 0x07u);
	EXPECT_EQ(res.data()[4], 0xCDu);
	EXPECT_EQ(res.data()[5], 0xABu);
}

TEST(commands_test, read_stack_result_command_validates_and_builds) {
	ucrate::read_stack_result_command cmd;

	cmd.stack_size = 0u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.stack_size = 16u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.stack_size = 15u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 2u);
	EXPECT_EQ(res.data()[0], 0x1Cu);
	EXPECT_EQ(res.data()[1], 15u);
}

TEST(commands_test, loop_stack_command_validates_and_builds) {
	ucrate::loop_stack_command cmd;
	cmd.start = 1u;
	cmd.page = 16u;
	cmd.interval_low = 0xF4u;
	cmd.interval_high = 0x01u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.page = 0xFFu;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 5u);
	EXPECT_EQ(res.data()[0], 0x1Du);
	EXPECT_EQ(res.data()[1], 0x01u);
	EXPECT_EQ(res.data()[2], 0xFFu);
	EXPECT_EQ(res.data()[3], 0xF4u);
	EXPECT_EQ(res.data()[4], 0x01u);
}

TEST(commands_test, execute_stack_command_validates_and_builds) {
	ucrate::execute_stack_command cmd;
	cmd.page = 16u;
	cmd.return_result = 1u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.page = 3u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 3u);
	EXPECT_EQ(res.data()[0], 0x1Eu);
	EXPECT_EQ(res.data()[1], 3u);
	EXPECT_EQ(res.data()[2], 1u);
}

TEST(commands_test, save_stack_command_validates_and_builds) {
	ucrate::save_stack_command cmd;
	cmd.page = 0xFFu;

	EXPECT_FALSE(cmd.is_valid());

	cmd.page = 7u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 2u);
	EXPECT_EQ(res.data()[0], 0x1Fu);
	EXPECT_EQ(res.data()[1], 7u);
}

TEST(commands_test, read_stack_command_validates_and_builds) {
	ucrate::read_stack_command cmd;
	cmd.page = 20u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.page = 0xFFu;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 2u);
	EXPECT_EQ(res.data()[0], 0x20u);
	EXPECT_EQ(res.data()[1], 0xFFu);
}

TEST(commands_test, delete_stack_command_validates_and_builds) {
	ucrate::delete_stack_command cmd;
	cmd.page = 16u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.page = 2u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 2u);
	EXPECT_EQ(res.data()[0], 0x21u);
	EXPECT_EQ(res.data()[1], 2u);
}

TEST(commands_test, insert_stack_op_command_validates_and_builds) {
	ucrate::insert_stack_op_command cmd;
	cmd.position = 2u;
	cmd.is_write = 1u;
	cmd.channel = 6u;
	cmd.station = 22u;
	cmd.subaddress = 1u;
	cmd.data_low = 0x34u;
	cmd.data_high = 0x12u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.channel = 3u;
	cmd.station = 24u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.station = 22u;
	cmd.subaddress = 16u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.subaddress = 1u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 7u);
	EXPECT_EQ(res.data()[0], 0x23u);
	EXPECT_EQ(res.data()[1], 2u);
	EXPECT_EQ(res.data()[2], 1u);
	EXPECT_EQ(res.data()[3], 0b011'10110u);
	EXPECT_EQ(res.data()[4], 1u);
	EXPECT_EQ(res.data()[5], 0x34u);
	EXPECT_EQ(res.data()[6], 0x12u);
}

TEST(commands_test, remove_stack_op_command_validates_and_builds) {
	ucrate::remove_stack_op_command cmd;
	cmd.position = 16u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.position = 4u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 2u);
	EXPECT_EQ(res.data()[0], 0x24u);
	EXPECT_EQ(res.data()[1], 4u);
}

TEST(commands_test, load_stack_to_ram_command_validates_and_builds) {
	ucrate::load_stack_to_ram_command cmd;
	cmd.page = 0xFFu;

	EXPECT_FALSE(cmd.is_valid());

	cmd.page = 5u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 2u);
	EXPECT_EQ(res.data()[0], 0x25u);
	EXPECT_EQ(res.data()[1], 5u);
}

TEST(commands_test, step_stack_command_validates_and_builds) {
	ucrate::step_stack_command cmd;
	cmd.page = 16u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.page = 0u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 2u);
	EXPECT_EQ(res.data()[0], 0x26u);
	EXPECT_EQ(res.data()[1], 0u);
}

TEST(commands_test, reset_counter_command_validates_and_builds) {
	ucrate::reset_counter_command cmd;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 1u);
	EXPECT_EQ(res.data()[0], 0x32u);
}

TEST(commands_test, get_profiling_result_command_validates_and_builds) {
	ucrate::get_profiling_result_command cmd;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 1u);
	EXPECT_EQ(res.data()[0], 0xF9u);
}

TEST(commands_test, control_profiling_command_validates_and_builds) {
	ucrate::control_profiling_command cmd;
	cmd.start = 1u;
	cmd.mode_code = 2u;

	EXPECT_FALSE(cmd.is_valid());

	cmd.mode_code = 1u;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 3u);
	EXPECT_EQ(res.data()[0], 0xFAu);
	EXPECT_EQ(res.data()[1], 1u);
	EXPECT_EQ(res.data()[2], 1u);
}

TEST(commands_test, get_firmware_version_command_validates_and_builds) {
	ucrate::get_firmware_version_command cmd;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 1u);
	EXPECT_EQ(res.data()[0], 0xFBu);
}

TEST(commands_test, restart_device_command_validates_and_builds) {
	ucrate::restart_device_command cmd;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 1u);
	EXPECT_EQ(res.data()[0], 0xFDu);
}

TEST(commands_test, enter_dfu_command_validates_and_builds) {
	ucrate::enter_dfu_command cmd;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 1u);
	EXPECT_EQ(res.data()[0], 0xFEu);
}

TEST(commands_test, get_status_command_validates_and_builds) {
	ucrate::get_status_command cmd;

	EXPECT_TRUE(cmd.is_valid());

	ucrate::request res = cmd.build();

	ASSERT_EQ(res.size(), 1u);
	EXPECT_EQ(res.data()[0], 0xFFu);
}

TEST(answers_test, set_serial_answer_parses_and_validates_size) {
	ucrate::response short_resp(1);
	ucrate::set_serial_answer ans;

	EXPECT_FALSE(ans.parse(short_resp));

	ucrate::response resp(2);
	resp.data()[0] = 0x15u;
	resp.data()[1] = 0x07u;

	ASSERT_TRUE(ans.parse(resp));
	EXPECT_EQ(ans.serial_number, 0x15u);
	EXPECT_EQ(ans.old_serial_number, 0x07u);
}

TEST(answers_test, block_read_status_answer_parses_bits) {
	ucrate::response invalid_resp(2);
	ucrate::block_read_status_answer ans;

	EXPECT_FALSE(ans.parse(invalid_resp));

	ucrate::response resp(1);
	resp.data()[0] = 0b10'101010u;

	ASSERT_TRUE(ans.parse(resp));
	EXPECT_EQ(ans.state_bits, 0b10u);
	EXPECT_EQ(ans.extra_bits, 0b101010u);
}

TEST(answers_test, module_command_answer_parses_status_and_data) {
	ucrate::response invalid_resp(2);
	ucrate::module_command_answer ans;

	EXPECT_FALSE(ans.parse(invalid_resp));

	ucrate::response resp(3);
	resp.data()[0] = 0b1101'0101u;
	resp.data()[1] = 0x34u;
	resp.data()[2] = 0x12u;

	ASSERT_TRUE(ans.parse(resp));
	EXPECT_EQ(ans.status.aerr, 1u);
	EXPECT_EQ(ans.status.lamint, 1u);
	EXPECT_EQ(ans.status.not_x, 1u);
	EXPECT_EQ(ans.status.not_q, 0u);
	EXPECT_EQ(ans.status.error, 1u);
	EXPECT_EQ(ans.status.parity, 0u);
	EXPECT_EQ(ans.status.tout, 1u);
	EXPECT_EQ(ans.data_low, 0x34u);
	EXPECT_EQ(ans.data_high, 0x12u);
}

TEST(answers_test, controller_command_answer_parses_gl_bits_and_data) {
	ucrate::response invalid_resp(4);
	ucrate::controller_command_answer ans;

	EXPECT_FALSE(ans.parse(invalid_resp));

	ucrate::response resp(3);
	resp.data()[0] = 0b0001'0110u;
	resp.data()[1] = 0xFFu;
	resp.data()[2] = 0x00u;

	ASSERT_TRUE(ans.parse(resp));
	EXPECT_EQ(ans.status.not_gl2, 1u);
	EXPECT_EQ(ans.status.not_gl1, 0u);
	EXPECT_EQ(ans.status.not_gl0, 1u);
	EXPECT_EQ(ans.status.parity, 1u);
	EXPECT_EQ(ans.status.tout, 0u);
	EXPECT_EQ(ans.data_low, 0xFFu);
	EXPECT_EQ(ans.data_high, 0x00u);
}

TEST(answers_test, stack16_answer_parses_multiple_items) {
	ucrate::response empty_resp(0);
	ucrate::stack16_answer ans;

	EXPECT_FALSE(ans.parse(empty_resp));

	ucrate::response unaligned_resp(4);
	EXPECT_FALSE(ans.parse(unaligned_resp));

	ucrate::response resp(6);
	resp.data()[0] = 0x00u;
	resp.data()[1] = 0xAAu;
	resp.data()[2] = 0xBBu;
	resp.data()[3] = 0b0001'1001u;
	resp.data()[4] = 0xCCu;
	resp.data()[5] = 0xDDu;

	ASSERT_TRUE(ans.parse(resp));
	ASSERT_EQ(ans.items.size(), 2u);

	EXPECT_EQ(ans.items[0].status.tout, 0u);
	EXPECT_EQ(ans.items[0].data_low, 0xAAu);
	EXPECT_EQ(ans.items[0].data_high, 0xBBu);

	EXPECT_EQ(ans.items[1].status.not_x, 1u);
	EXPECT_EQ(ans.items[1].status.not_q, 1u);
	EXPECT_EQ(ans.items[1].status.tout, 1u);
	EXPECT_EQ(ans.items[1].data_low, 0xCCu);
	EXPECT_EQ(ans.items[1].data_high, 0xDDu);
}

TEST(answers_test, stack_result_answer_parses_header_and_items) {
	ucrate::response short_resp(3);
	ucrate::stack_result_answer ans;

	EXPECT_FALSE(ans.parse(short_resp));

	ucrate::response resp(7);
	resp.data()[0] = 2u;
	resp.data()[1] = 0x00u;
	resp.data()[2] = 0x11u;
	resp.data()[3] = 0x22u;
	resp.data()[4] = 0x02u;
	resp.data()[5] = 0x33u;
	resp.data()[6] = 0x44u;

	ASSERT_TRUE(ans.parse(resp));
	EXPECT_EQ(ans.real_stack_size, 2u);
	ASSERT_EQ(ans.items.size(), 2u);

	EXPECT_EQ(ans.items[0].data_low, 0x11u);
	EXPECT_EQ(ans.items[0].data_high, 0x22u);
	EXPECT_EQ(ans.items[1].status.parity, 1u);
	EXPECT_EQ(ans.items[1].data_low, 0x33u);
	EXPECT_EQ(ans.items[1].data_high, 0x44u);
}

TEST(answers_test, read_stack_answer_parses_empty_and_filled_pages) {
	ucrate::response short_resp(60);
	ucrate::read_stack_answer ans;

	EXPECT_FALSE(ans.parse(short_resp));

	ucrate::response empty_page(61);
	empty_page.data()[0] = 0xFFu;

	ASSERT_TRUE(ans.parse(empty_page));
	EXPECT_EQ(ans.real_stack_size, 0xFFu);
	EXPECT_TRUE(ans.items.empty());

	ucrate::response invalid_size_page(61);
	invalid_size_page.data()[0] = 16u;

	EXPECT_FALSE(ans.parse(invalid_size_page));

	ucrate::response filled_page(61);
	filled_page.data()[0] = 1u;
	filled_page.data()[1] = 0b011'10010u;
	filled_page.data()[2] = 0b1'0000100u;
	filled_page.data()[3] = 0x78u;
	filled_page.data()[4] = 0x56u;

	ASSERT_TRUE(ans.parse(filled_page));
	EXPECT_EQ(ans.real_stack_size, 1u);
	ASSERT_EQ(ans.items.size(), 1u);
	EXPECT_EQ(ans.items[0].channel, 3u);
	EXPECT_EQ(ans.items[0].station, 18u);
	EXPECT_EQ(ans.items[0].is_write, 1u);
	EXPECT_EQ(ans.items[0].subaddress, 4u);
	EXPECT_EQ(ans.items[0].data_low, 0x78u);
	EXPECT_EQ(ans.items[0].data_high, 0x56u);
}

TEST(answers_test, step_stack_answer_parses_all_fields) {
	ucrate::response short_resp(7);
	ucrate::step_stack_answer ans;

	EXPECT_FALSE(ans.parse(short_resp));

	ucrate::response resp(8);
	resp.data()[0] = 0b0100'0000u;
	resp.data()[1] = 0x11u;
	resp.data()[2] = 0x22u;
	resp.data()[3] = 3u;
	resp.data()[4] = 0b010'01010u;
	resp.data()[5] = 0b1'0000001u;
	resp.data()[6] = 0x33u;
	resp.data()[7] = 0x44u;

	ASSERT_TRUE(ans.parse(resp));
	EXPECT_EQ(ans.status.lamint, 1u);
	EXPECT_EQ(ans.data_low, 0x11u);
	EXPECT_EQ(ans.data_high, 0x22u);
	EXPECT_EQ(ans.position, 3u);
	EXPECT_EQ(ans.executed_item.channel, 2u);
	EXPECT_EQ(ans.executed_item.station, 10u);
	EXPECT_EQ(ans.executed_item.is_write, 1u);
	EXPECT_EQ(ans.executed_item.subaddress, 1u);
	EXPECT_EQ(ans.executed_item.data_low, 0x33u);
	EXPECT_EQ(ans.executed_item.data_high, 0x44u);
}

TEST(answers_test, stack24_answer_parses_24bit_words) {
	ucrate::response unaligned_resp(5);
	ucrate::stack24_answer ans;

	EXPECT_FALSE(ans.parse(unaligned_resp));

	ucrate::response resp(8);
	resp.data()[0] = 0x00u;
	resp.data()[1] = 0x56u;
	resp.data()[2] = 0x34u;
	resp.data()[3] = 0x12u;
	resp.data()[4] = 0x01u;
	resp.data()[5] = 0xEFu;
	resp.data()[6] = 0xCDu;
	resp.data()[7] = 0xABu;

	ASSERT_TRUE(ans.parse(resp));
	ASSERT_EQ(ans.items.size(), 2u);
	EXPECT_EQ(ans.items[0].status.tout, 0u);
	EXPECT_EQ(ans.items[0].data_low, 0x56u);
	EXPECT_EQ(ans.items[0].data_mid, 0x34u);
	EXPECT_EQ(ans.items[0].data_high, 0x12u);
	EXPECT_EQ(ans.items[1].status.tout, 1u);
	EXPECT_EQ(ans.items[1].data_low, 0xEFu);
	EXPECT_EQ(ans.items[1].data_mid, 0xCDu);
	EXPECT_EQ(ans.items[1].data_high, 0xABu);
}

TEST(answers_test, profiling_result_answer_parses_count) {
	ucrate::response short_resp(1);
	ucrate::profiling_result_answer ans;

	EXPECT_FALSE(ans.parse(short_resp));

	ucrate::response resp(2);
	resp.data()[0] = 0xA0u;
	resp.data()[1] = 0x0Fu;

	ASSERT_TRUE(ans.parse(resp));
	EXPECT_EQ(ans.count_low, 0xA0u);
	EXPECT_EQ(ans.count_high, 0x0Fu);
}

TEST(answers_test, firmware_version_answer_parses_version_and_date) {
	ucrate::response short_resp(5);
	ucrate::firmware_version_answer ans;

	EXPECT_FALSE(ans.parse(short_resp));

	ucrate::response resp(6);
	resp.data()[0] = 1u;
	resp.data()[1] = 25u;
	resp.data()[2] = 'a';
	resp.data()[3] = 6u;
	resp.data()[4] = 7u;
	resp.data()[5] = 24u;

	ASSERT_TRUE(ans.parse(resp));
	EXPECT_EQ(ans.major, 1u);
	EXPECT_EQ(ans.minor, 25u);
	EXPECT_EQ(ans.letter, 'a');
	EXPECT_EQ(ans.day, 6u);
	EXPECT_EQ(ans.month, 7u);
	EXPECT_EQ(ans.year, 24u);
}

TEST(answers_test, status_answer_parses_flags_and_payload) {
	ucrate::response short_resp(7);
	ucrate::status_answer ans;

	EXPECT_FALSE(ans.parse(short_resp));

	ucrate::response resp(8);
	resp.data()[0] = 6u;
	resp.data()[1] = 0b1010'0111u;
	resp.data()[2] = 0x01u;
	resp.data()[3] = 0x02u;
	resp.data()[4] = 0x03u;
	resp.data()[5] = 0x04u;
	resp.data()[6] = 0x05u;
	resp.data()[7] = 0x06u;

	ASSERT_TRUE(ans.parse(resp));
	EXPECT_EQ(ans.device_id, 6u);
	EXPECT_EQ(ans.serial_number, 0x0Au);
	EXPECT_EQ(ans.block_mode, 1u);
	EXPECT_EQ(ans.profiling, 1u);
	EXPECT_EQ(ans.is_counter, 1u);
	EXPECT_EQ(ans.byte2, 0x01u);
	EXPECT_EQ(ans.byte3, 0x02u);
	EXPECT_EQ(ans.byte4, 0x03u);
	EXPECT_EQ(ans.byte5, 0x04u);
	EXPECT_EQ(ans.byte6, 0x05u);
	EXPECT_EQ(ans.byte7, 0x06u);
}