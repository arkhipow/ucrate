#pragma once

#include "transport.hpp"

namespace ucrate {

	class adapter {
	private:
		transport& _io;

	public:
		adapter(transport& io);

		int read16(std::uint8_t channel, std::uint8_t station, std::uint8_t subaddress, std::uint16_t& data);
		int write16(std::uint8_t channel, std::uint8_t station, std::uint8_t subaddress, std::uint16_t data);

		int read24(std::uint8_t channel, std::uint8_t station, std::uint8_t subaddress, std::uint32_t& data);
		int write24(std::uint8_t channel, std::uint8_t station, std::uint8_t subaddress, std::uint32_t data);
	};

}