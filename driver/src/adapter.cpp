#include "adapter.hpp"

#include "commands.hpp"
#include "stack_commands.hpp"

namespace {

	int encode_status(const ucrate::operation_status& st) {
		if (st.tout != 0 || st.aerr != 0) {
			return -1;
		}

		return ((st.lamint & 1) << 2) | ((st.not_q & 1) << 1) | (st.not_x & 1);
	}

}

ucrate::adapter::adapter(transport& io) : _io(io) {

}

int ucrate::adapter::read16(std::uint8_t channel, std::uint8_t station, std::uint8_t subaddress, std::uint16_t& data) {
	stack16_command cmd;
	cmd.add({ channel, station, 0, subaddress, 0, 0 });

	if (!cmd.is_valid()) {
		return -1;
	}

	response resp;
	if (!_io.transfer(cmd.build(), resp, 3)) {
		return -1;
	}

	module_command_answer ans;
	if (!ans.parse(resp)) {
		return -1;
	}

	int status = encode_status(ans.status);
	if (status < 0) {
		return -1;
	}

	data = static_cast<std::uint16_t>(ans.data_low) | (static_cast<std::uint16_t>(ans.data_high) << 8);
	
	return status;
}

int ucrate::adapter::write16(std::uint8_t channel, std::uint8_t station, std::uint8_t subaddress, std::uint16_t data) {
	stack16_command cmd;
	cmd.add({ channel, station, 1, subaddress, static_cast<std::uint8_t>(data & 0xFFu), static_cast<std::uint8_t>((data >> 8) & 0xFFu) });

	if (!cmd.is_valid()) {
		return -1;
	}

	response resp;
	if (!_io.transfer(cmd.build(), resp, 3)) {
		return -1;
	}

	module_command_answer ans;
	if (!ans.parse(resp)) {
		return -1;
	}

	return encode_status(ans.status);
}

int ucrate::adapter::read24(std::uint8_t channel, std::uint8_t station, std::uint8_t subaddress, std::uint32_t& data) {
	stack24_command cmd;
	cmd.add({ channel, station, 0, subaddress, 0, 0, 0 });

	if (!cmd.is_valid()) {
		return -1;
	}

	response resp;
	if (!_io.transfer(cmd.build(), resp, 4)) {
		return -1;
	}

	stack24_answer ans;
	if (!ans.parse(resp) || ans.items.size() != 1) {
		return -1;
	}

	int status = encode_status(ans.items[0].status);
	if (status < 0) {
		return -1;
	}

	data = static_cast<std::uint32_t>(ans.items[0].data_low)
		| (static_cast<std::uint32_t>(ans.items[0].data_mid) << 8)
		| (static_cast<std::uint32_t>(ans.items[0].data_high) << 16);

	return status;
}

int ucrate::adapter::write24(std::uint8_t channel, std::uint8_t station, std::uint8_t subaddress, std::uint32_t data) {
	stack24_command cmd;
	cmd.add({ channel, station, 1, subaddress, static_cast<std::uint8_t>(data & 0xFFu), static_cast<std::uint8_t>((data >> 8) & 0xFFu), static_cast<std::uint8_t>((data >> 16) & 0xFFu) });

	if (!cmd.is_valid()) {
		return -1;
	}

	response resp;
	if (!_io.transfer(cmd.build(), resp, 4)) {
		return -1;
	}

	stack24_answer ans;
	if (!ans.parse(resp) || ans.items.size() != 1) {
		return -1;
	}

	return encode_status(ans.items[0].status);
}