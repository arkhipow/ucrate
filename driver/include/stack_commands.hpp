#pragma once

#include "request.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace ucrate {

	struct stack16_operation {
		std::uint8_t channel;
		std::uint8_t station;
		std::uint8_t is_write;
		std::uint8_t subaddress;
		std::uint8_t data_low;
		std::uint8_t data_high;
	};

	class stack16_command {
	private:
		std::vector<stack16_operation> _operations;

	public:
		stack16_command() = default;

		void add(const stack16_operation& op);
		void clear();
		std::size_t size() const;

		bool is_valid() const;
		request build() const;
		request build_load_ram() const;
	};

	struct stack24_operation {
		std::uint8_t channel;
		std::uint8_t station;
		std::uint8_t is_write;
		std::uint8_t subaddress;
		std::uint8_t data_low;
		std::uint8_t data_mid;
		std::uint8_t data_high;
	};

	class stack24_command {
	private:
		std::vector<stack24_operation> _operations;

	public:
		stack24_command() = default;

		void add(const stack24_operation& op);
		void clear();
		std::size_t size() const;

		bool is_valid() const;
		request build() const;
	};

}