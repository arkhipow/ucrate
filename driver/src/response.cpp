#include "response.hpp"

ucrate::response::response(std::size_t size) : _data(size, 0) {

}

std::uint8_t* ucrate::response::data() {
	return _data.data();
}

const std::uint8_t* ucrate::response::data() const {
	return _data.data();
}

std::size_t ucrate::response::size() const {
	return _data.size();
}

void ucrate::response::resize(std::size_t new_size) {
	_data.resize(new_size);
}

std::vector<std::uint8_t>& ucrate::response::buffer() {
	return _data;
}

const std::vector<std::uint8_t>& ucrate::response::buffer() const {
	return _data;
}