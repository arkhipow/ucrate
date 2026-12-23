#pragma once

#include "bit_base.hpp"

#include <climits>

namespace ucrate {

	class bit_out : virtual public bit_base {
	protected:
		std::size_t _w_pos;

	public:
		bit_out();

		template <std::size_t bits, std::integral type>
		bit_out& add(type val);

		void reset_write();
		std::size_t write_pos() const;
	};

	template <std::size_t bits, std::integral type>
	bit_out& bit_out::add(type val) {
		static_assert(bits > 0 && bits <= sizeof(type) * CHAR_BIT, "invalid bit count");

		for (std::size_t i = 0; i < bits; ++i) {
			if (_w_pos / CHAR_BIT >= _bytes) {
				break;
			}

			bool bit = (val >> (bits - 1 - i)) & 1;

			std::size_t byte_index = _w_pos / CHAR_BIT;
			std::size_t bit_index = (CHAR_BIT - 1) - (_w_pos % CHAR_BIT);

			if (bit) {
				_data[byte_index] |= (1u << bit_index);
			}

			else {
				_data[byte_index] &= ~(1u << bit_index);
			}

			++_w_pos;
		}

		return *this;
	}

}