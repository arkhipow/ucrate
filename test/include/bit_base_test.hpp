#pragma once

#include "bit_base.hpp"

class testable_bit_base : public ucrate::bit_base {
public:
	std::uint8_t* data() const;
	std::size_t bytes() const;
};