#pragma once

#include "request.hpp"
#include "response.hpp"

#include <cstdint>

namespace ucrate {

	struct set_serial_command {
		std::uint8_t serial_number;

		bool is_valid() const;
		request build() const;
	};

	struct blink_led_command {
		std::uint8_t channel_mask;

		bool is_valid() const;
		request build() const;
	};

	struct block_read_command {
		std::uint8_t size_byte0;
		std::uint8_t size_byte1;
		std::uint8_t size_byte2;
		std::uint8_t size_byte3;

		bool is_valid() const;
		request build() const;
	};

	struct controller_command {
		std::uint8_t operation_code;
		std::uint8_t channel;
		std::uint8_t station;
		std::uint8_t subaddress;
		std::uint8_t data_low;
		std::uint8_t data_high;

		bool is_valid() const;
		request build() const;
	};

	struct read_stack_result_command {
		std::uint8_t stack_size;

		bool is_valid() const;
		request build() const;
	};

	struct loop_stack_command {
		std::uint8_t start;
		std::uint8_t page;
		std::uint8_t interval_low;
		std::uint8_t interval_high;

		bool is_valid() const;
		request build() const;
	};

	struct execute_stack_command {
		std::uint8_t page;
		std::uint8_t return_result;

		bool is_valid() const;
		request build() const;
	};

	struct save_stack_command {
		std::uint8_t page;

		bool is_valid() const;
		request build() const;
	};

	struct read_stack_command {
		std::uint8_t page;

		bool is_valid() const;
		request build() const;
	};

	struct delete_stack_command {
		std::uint8_t page;

		bool is_valid() const;
		request build() const;
	};

	struct insert_stack_op_command {
		std::uint8_t position;
		std::uint8_t is_write;
		std::uint8_t channel;
		std::uint8_t station;
		std::uint8_t subaddress;
		std::uint8_t data_low;
		std::uint8_t data_high;

		bool is_valid() const;
		request build() const;
	};

	struct remove_stack_op_command {
		std::uint8_t position;

		bool is_valid() const;
		request build() const;
	};

	struct load_stack_to_ram_command {
		std::uint8_t page;

		bool is_valid() const;
		request build() const;
	};

	struct step_stack_command {
		std::uint8_t page;

		bool is_valid() const;
		request build() const;
	};

	struct reset_counter_command {
		bool is_valid() const;
		request build() const;
	};

	struct get_profiling_result_command {
		bool is_valid() const;
		request build() const;
	};

	struct control_profiling_command {
		std::uint8_t start;
		std::uint8_t mode_code;

		bool is_valid() const;
		request build() const;
	};

	struct get_firmware_version_command {
		bool is_valid() const;
		request build() const;
	};

	struct restart_device_command {
		bool is_valid() const;
		request build() const;
	};

	struct enter_dfu_command {
		bool is_valid() const;
		request build() const;
	};

	struct get_status_command {
		bool is_valid() const;
		request build() const;
	};

}

namespace ucrate {

	struct operation_status {
		std::uint8_t aerr;
		std::uint8_t lamint;
		std::uint8_t not_x;
		std::uint8_t not_q;
		std::uint8_t error;
		std::uint8_t parity;
		std::uint8_t tout;
	};

	struct controller_status {
		std::uint8_t not_gl2;
		std::uint8_t not_gl1;
		std::uint8_t not_gl0;
		std::uint8_t parity;
		std::uint8_t tout;
	};

	struct set_serial_answer {
		std::uint8_t serial_number;
		std::uint8_t old_serial_number;

		bool parse(response& resp);
	};

	struct block_read_status_answer {
		std::uint8_t state_bits;
		std::uint8_t extra_bits;

		bool parse(response& resp);
	};

	struct module_command_answer {
		operation_status status;
		std::uint8_t data_low;
		std::uint8_t data_high;

		bool parse(response& resp);
	};

	struct controller_command_answer {
		controller_status status;
		std::uint8_t data_low;
		std::uint8_t data_high;

		bool parse(response& resp);
	};

	struct stack16_answer {
		std::vector<module_command_answer> items;

		bool parse(response& resp);
	};

	struct stack_result_answer {
		std::uint8_t real_stack_size;
		std::vector<module_command_answer> items;

		bool parse(response& resp);
	};

	struct stack_page_item {
		std::uint8_t channel;
		std::uint8_t station;
		std::uint8_t is_write;
		std::uint8_t subaddress;
		std::uint8_t data_low;
		std::uint8_t data_high;
	};

	struct read_stack_answer {
		std::uint8_t real_stack_size;
		std::vector<stack_page_item> items;

		bool parse(response& resp);
	};

	struct step_stack_answer {
		operation_status status;
		std::uint8_t data_low;
		std::uint8_t data_high;
		std::uint8_t position;
		stack_page_item executed_item;

		bool parse(response& resp);
	};

	struct stack24_item_answer {
		operation_status status;
		std::uint8_t data_low;
		std::uint8_t data_mid;
		std::uint8_t data_high;
	};

	struct stack24_answer {
		std::vector<stack24_item_answer> items;

		bool parse(response& resp);
	};

	struct profiling_result_answer {
		std::uint8_t count_low;
		std::uint8_t count_high;

		bool parse(response& resp);
	};

	struct firmware_version_answer {
		std::uint8_t major;
		std::uint8_t minor;
		std::uint8_t letter;
		std::uint8_t day;
		std::uint8_t month;
		std::uint8_t year;

		bool parse(response& resp);
	};

	struct status_answer {
		std::uint8_t device_id;
		std::uint8_t serial_number;
		std::uint8_t block_mode;
		std::uint8_t profiling;
		std::uint8_t is_counter;
		std::uint8_t byte2;
		std::uint8_t byte3;
		std::uint8_t byte4;
		std::uint8_t byte5;
		std::uint8_t byte6;
		std::uint8_t byte7;

		bool parse(response& resp);
	};

}