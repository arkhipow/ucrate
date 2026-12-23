#include "stack_commands.hpp"

#include "bit_stream.hpp"

namespace {

	ucrate::request build_stack16_packet(std::uint8_t cmd_code, const std::vector<ucrate::stack16_operation>& ops) {
		std::uint8_t count = static_cast<std::uint8_t>(ops.size() > 15 ? 15 : ops.size());
		ucrate::request req(2 + static_cast<std::size_t>(count) * 4);

		auto out = ucrate::bit_stream::view(req.buffer());
		out.add<8>(cmd_code);
		out.add<8>(count);

		for (std::size_t i = 0; i < count; ++i) {
			out.add<3>(ops[i].channel);
			out.add<5>(ops[i].station);
			out.add<1>(ops[i].is_write ? 1 : 0);
			out.add<7>(ops[i].subaddress);
			out.add<8>(ops[i].data_low);
			out.add<8>(ops[i].data_high);
		}

		return req;
	}

}

void ucrate::stack16_command::add(const stack16_operation& op) {
	_operations.push_back(op);
}

void ucrate::stack16_command::clear() {
	_operations.clear();
}

std::size_t ucrate::stack16_command::size() const {
	return _operations.size();
}

bool ucrate::stack16_command::is_valid() const {
	if (_operations.empty() || _operations.size() > 15) {
		return false;
	}

	for (const auto& op : _operations) {
		if (op.channel > 5 || op.station > 23 || op.subaddress > 15) {
			return false;
		}
	}

	return true;
}

ucrate::request ucrate::stack16_command::build() const {
	return build_stack16_packet(0x00, _operations);
}

ucrate::request ucrate::stack16_command::build_load_ram() const {
	return build_stack16_packet(0x1B, _operations);
}

void ucrate::stack24_command::add(const stack24_operation& op) {
	_operations.push_back(op);
}

void ucrate::stack24_command::clear() {
	_operations.clear();
}

std::size_t ucrate::stack24_command::size() const {
	return _operations.size();
}

bool ucrate::stack24_command::is_valid() const {
	if (_operations.empty() || _operations.size() > 12) {
		return false;
	}

	for (const auto& op : _operations) {
		if (op.channel > 5 || op.station < 1 || op.station > 23 || op.subaddress > 15) {
			return false;
		}
	}

	return true;
}

ucrate::request ucrate::stack24_command::build() const {
	std::uint8_t count = static_cast<std::uint8_t>(_operations.size() > 12 ? 12 : _operations.size());
	ucrate::request req(2 + static_cast<std::size_t>(count) * 5);

	auto out = ucrate::bit_stream::view(req.buffer());
	out.add<8>(0x31);
	out.add<8>(count);

	for (std::size_t i = 0; i < count; ++i) {
		out.add<3>(_operations[i].channel);
		out.add<5>(_operations[i].station);
		out.add<1>(_operations[i].is_write ? 1 : 0);
		out.add<7>(_operations[i].subaddress);
		out.add<8>(_operations[i].data_low);
		out.add<8>(_operations[i].data_mid);
		out.add<8>(_operations[i].data_high);
	}

	return req;
}