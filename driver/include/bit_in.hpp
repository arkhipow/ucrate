#pragma once

#include "bit_base.hpp"

#include <climits>

namespace ucrate {

	class bit_in : virtual public bit_base {
	protected:
		std::size_t _r_pos;

	public:
		bit_in();

		template <std::size_t bits, std::integral type = std::uint8_t>
		type get();

		void reset_read();
		std::size_t read_pos() const;
	};

	template <std::size_t bits, std::integral type>
	type bit_in::get() {
		static_assert(bits > 0 && bits <= sizeof(type) * CHAR_BIT, "invalid bit count");

		type res = 0;

		for (std::size_t i = 0; i < bits; ++i) {
			if (_r_pos / CHAR_BIT >= _bytes) {
				break;
			}

			std::size_t byte_index = _r_pos / CHAR_BIT;
			std::size_t bit_index = (CHAR_BIT - 1) - (_r_pos % CHAR_BIT);

			res = (res << 1) | ((_data[byte_index] >> bit_index) & 1);

			++_r_pos;
		}

		return res;
	}

}