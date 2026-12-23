#include "bit_in.hpp"

ucrate::bit_in::bit_in() : _r_pos(0) {

}

void ucrate::bit_in::reset_read() {
	_r_pos = 0;
}

std::size_t ucrate::bit_in::read_pos() const {
	return _r_pos;
}