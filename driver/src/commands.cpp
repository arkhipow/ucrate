#include "commands.hpp"

#include "bit_stream.hpp"

bool ucrate::set_serial_command::is_valid() const {
	return true;
}

ucrate::request ucrate::set_serial_command::build() const {
	request res(2);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x01);
	out.add<8>(serial_number);

	return res;
}

bool ucrate::blink_led_command::is_valid() const {
	return channel_mask <= 0x3F;
}

ucrate::request ucrate::blink_led_command::build() const {
	request res(2);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x02);
	out.add<2>(0);
	out.add<6>(channel_mask);

	return res;
}

bool ucrate::block_read_command::is_valid() const {
	return (size_byte0 | size_byte1 | size_byte2 | size_byte3) != 0;
}

ucrate::request ucrate::block_read_command::build() const {
	request res(6);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x05);
	out.add<8>(size_byte0);
	out.add<8>(size_byte1);
	out.add<8>(size_byte2);
	out.add<8>(size_byte3);
	out.add<8>(0);

	return res;
}

bool ucrate::controller_command::is_valid() const {
	if (operation_code > 8 || channel > 5 || station > 23 || subaddress > 15) {
		return false;
	}

	if (operation_code == 2 && data_high != 0) {
		return false;
	}

	return true;
}

ucrate::request ucrate::controller_command::build() const {
	request res(6);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x11);
	out.add<8>(operation_code);
	out.add<3>(channel);
	out.add<5>(station);
	out.add<1>(0);
	out.add<7>(subaddress);
	out.add<8>(data_low);
	out.add<8>(data_high);

	return res;
}

bool ucrate::read_stack_result_command::is_valid() const {
	return stack_size >= 1 && stack_size <= 15;
}

ucrate::request ucrate::read_stack_result_command::build() const {
	request res(2);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x1C);
	out.add<8>(stack_size);

	return res;
}

bool ucrate::loop_stack_command::is_valid() const {
	return page <= 15 || page == 0xFF;
}

ucrate::request ucrate::loop_stack_command::build() const {
	request res(5);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x1D);
	out.add<8>(start);
	out.add<8>(page);
	out.add<8>(interval_low);
	out.add<8>(interval_high);

	return res;
}

bool ucrate::execute_stack_command::is_valid() const {
	return page <= 15 || page == 0xFF;
}

ucrate::request ucrate::execute_stack_command::build() const {
	request res(3);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x1E);
	out.add<8>(page);
	out.add<8>(return_result);

	return res;
}

bool ucrate::save_stack_command::is_valid() const {
	return page <= 15;
}

ucrate::request ucrate::save_stack_command::build() const {
	request res(2);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x1F);
	out.add<8>(page);

	return res;
}

bool ucrate::read_stack_command::is_valid() const {
	return page <= 15 || page == 0xFF;
}

ucrate::request ucrate::read_stack_command::build() const {
	request res(2);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x20);
	out.add<8>(page);

	return res;
}

bool ucrate::delete_stack_command::is_valid() const {
	return page <= 15 || page == 0xFF;
}

ucrate::request ucrate::delete_stack_command::build() const {
	request res(2);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x21);
	out.add<8>(page);

	return res;
}

bool ucrate::insert_stack_op_command::is_valid() const {
	return channel <= 5 && station <= 23 && subaddress <= 15;
}

ucrate::request ucrate::insert_stack_op_command::build() const {
	request res(7);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x23);
	out.add<8>(position);
	out.add<8>(is_write);
	out.add<3>(channel);
	out.add<5>(station);
	out.add<1>(0);
	out.add<7>(subaddress);
	out.add<8>(data_low);
	out.add<8>(data_high);

	return res;
}

bool ucrate::remove_stack_op_command::is_valid() const {
	return position <= 15;
}

ucrate::request ucrate::remove_stack_op_command::build() const {
	request res(2);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x24);
	out.add<8>(position);

	return res;
}

bool ucrate::load_stack_to_ram_command::is_valid() const {
	return page <= 15;
}

ucrate::request ucrate::load_stack_to_ram_command::build() const {
	request res(2);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x25);
	out.add<8>(page);

	return res;
}

bool ucrate::step_stack_command::is_valid() const {
	return page <= 15 || page == 0xFF;
}

ucrate::request ucrate::step_stack_command::build() const {
	request res(2);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x26);
	out.add<8>(page);

	return res;
}

bool ucrate::reset_counter_command::is_valid() const {
	return true;
}

ucrate::request ucrate::reset_counter_command::build() const {
	request res(1);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0x32);

	return res;
}

bool ucrate::get_profiling_result_command::is_valid() const {
	return true;
}

ucrate::request ucrate::get_profiling_result_command::build() const {
	request res(1);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0xF9);

	return res;
}

bool ucrate::control_profiling_command::is_valid() const {
	return mode_code <= 1;
}

ucrate::request ucrate::control_profiling_command::build() const {
	request res(3);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0xFA);
	out.add<8>(start);
	out.add<8>(mode_code);

	return res;
}

bool ucrate::get_firmware_version_command::is_valid() const {
	return true;
}

ucrate::request ucrate::get_firmware_version_command::build() const {
	request res(1);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0xFB);

	return res;
}

bool ucrate::restart_device_command::is_valid() const {
	return true;
}

ucrate::request ucrate::restart_device_command::build() const {
	request res(1);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0xFD);

	return res;
}

bool ucrate::enter_dfu_command::is_valid() const {
	return true;
}

ucrate::request ucrate::enter_dfu_command::build() const {
	request res(1);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0xFE);

	return res;
}

bool ucrate::get_status_command::is_valid() const {
	return true;
}

ucrate::request ucrate::get_status_command::build() const {
	request res(1);

	auto out = bit_stream::view(res.buffer());
	out.add<8>(0xFF);

	return res;
}

namespace {

	ucrate::operation_status read_operation_status(ucrate::bit_stream& in) {
		ucrate::operation_status st = {};

		st.aerr = in.get<1>();
		st.lamint = in.get<1>();
		in.get<1>();
		st.not_x = in.get<1>();
		st.not_q = in.get<1>();
		st.error = in.get<1>();
		st.parity = in.get<1>();
		st.tout = in.get<1>();

		return st;
	}

	ucrate::controller_status read_controller_status(ucrate::bit_stream& in) {
		ucrate::controller_status st = {};

		in.get<3>();
		st.not_gl2 = in.get<1>();
		st.not_gl1 = in.get<1>();
		st.not_gl0 = in.get<1>();
		st.parity = in.get<1>();
		st.tout = in.get<1>();

		return st;
	}

	ucrate::stack_page_item read_page_item(ucrate::bit_stream& in) {
		ucrate::stack_page_item item = {};

		item.channel = in.get<3>();
		item.station = in.get<5>();
		item.is_write = in.get<1>();
		item.subaddress = in.get<7>();
		item.data_low = in.get<8>();
		item.data_high = in.get<8>();

		return item;
	}

}

bool ucrate::set_serial_answer::parse(response& resp) {
	if (resp.size() != 2) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	serial_number = in.get<8>();
	old_serial_number = in.get<8>();

	return true;
}

bool ucrate::block_read_status_answer::parse(response& resp) {
	if (resp.size() != 1) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	state_bits = in.get<2>();
	extra_bits = in.get<6>();

	return true;
}

bool ucrate::module_command_answer::parse(response& resp) {
	if (resp.size() != 3) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	status = read_operation_status(in);
	data_low = in.get<8>();
	data_high = in.get<8>();

	return true;
}

bool ucrate::controller_command_answer::parse(response& resp) {
	if (resp.size() != 3) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	status = read_controller_status(in);
	data_low = in.get<8>();
	data_high = in.get<8>();

	return true;
}

bool ucrate::stack16_answer::parse(response& resp) {
	if (resp.size() == 0 || resp.size() % 3 != 0) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	std::size_t count = resp.size() / 3;
	items.resize(count);

	for (std::size_t i = 0; i < count; ++i) {
		items[i].status = read_operation_status(in);
		items[i].data_low = in.get<8>();
		items[i].data_high = in.get<8>();
	}

	return true;
}

bool ucrate::stack_result_answer::parse(response& resp) {
	if (resp.size() < 4 || (resp.size() - 1) % 3 != 0) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	real_stack_size = in.get<8>();

	std::size_t count = (resp.size() - 1) / 3;
	items.resize(count);

	for (std::size_t i = 0; i < count; ++i) {
		items[i].status = read_operation_status(in);
		items[i].data_low = in.get<8>();
		items[i].data_high = in.get<8>();
	}

	return true;
}

bool ucrate::read_stack_answer::parse(response& resp) {
	if (resp.size() != 61) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	real_stack_size = in.get<8>();

	if (real_stack_size == 0xFF) {
		items.clear();
		return true;
	}

	if (real_stack_size > 15) {
		return false;
	}

	items.resize(real_stack_size);

	for (std::size_t i = 0; i < real_stack_size; ++i) {
		items[i] = read_page_item(in);
	}

	return true;
}

bool ucrate::step_stack_answer::parse(response& resp) {
	if (resp.size() != 8) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	status = read_operation_status(in);
	data_low = in.get<8>();
	data_high = in.get<8>();
	position = in.get<8>();
	executed_item = read_page_item(in);

	return true;
}

bool ucrate::stack24_answer::parse(response& resp) {
	if (resp.size() == 0 || resp.size() % 4 != 0) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	std::size_t count = resp.size() / 4;
	items.resize(count);

	for (std::size_t i = 0; i < count; ++i) {
		items[i].status = read_operation_status(in);
		items[i].data_low = in.get<8>();
		items[i].data_mid = in.get<8>();
		items[i].data_high = in.get<8>();
	}

	return true;
}

bool ucrate::profiling_result_answer::parse(response& resp) {
	if (resp.size() != 2) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	count_low = in.get<8>();
	count_high = in.get<8>();

	return true;
}

bool ucrate::firmware_version_answer::parse(response& resp) {
	if (resp.size() != 6) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	major = in.get<8>();
	minor = in.get<8>();
	letter = in.get<8>();
	day = in.get<8>();
	month = in.get<8>();
	year = in.get<8>();

	return true;
}

bool ucrate::status_answer::parse(response& resp) {
	if (resp.size() != 8) {
		return false;
	}

	auto in = bit_stream::view(resp.buffer());
	device_id = in.get<8>();
	serial_number = in.get<4>();
	in.get<1>();
	block_mode = in.get<1>();
	profiling = in.get<1>();
	is_counter = in.get<1>();
	byte2 = in.get<8>();
	byte3 = in.get<8>();
	byte4 = in.get<8>();
	byte5 = in.get<8>();
	byte6 = in.get<8>();
	byte7 = in.get<8>();

	return true;
}