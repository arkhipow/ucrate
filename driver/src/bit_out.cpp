#include "bit_out.hpp"

ucrate::bit_out::bit_out() : _w_pos(0) {

}

void ucrate::bit_out::reset_write() {
	_w_pos = 0;
}

std::size_t ucrate::bit_out::write_pos() const {
	return _w_pos;
}