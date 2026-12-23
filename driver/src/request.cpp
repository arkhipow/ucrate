#include "request.hpp"

ucrate::request::request(std::size_t size) : _data(size, 0) {}

std::uint8_t* ucrate::request::data() {
	return _data.data();
}

const std::uint8_t* ucrate::request::data() const {
	return _data.data();
}

std::size_t ucrate::request::size() const {
	return _data.size();
}

void ucrate::request::resize(std::size_t new_size) {
	_data.resize(new_size);
}

std::vector<std::uint8_t>& ucrate::request::buffer() {
	return _data;
}

const std::vector<std::uint8_t>& ucrate::request::buffer() const {
	return _data;
}