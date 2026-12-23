#pragma once

#include "bit_in.hpp"
#include "bit_out.hpp"

namespace ucrate {

	class bit_stream : public bit_in, public bit_out {
	public:
		bit_stream() = default;

		template <byte_buffer container>
		explicit bit_stream(container& c);

		template <byte_array type, std::size_t size>
		explicit bit_stream(type(&arr)[size]);

		template <byte_buffer container>
		static bit_stream view(container& c);

		template <byte_array type, std::size_t size>
		static bit_stream view(type(&arr)[size]);

		template <byte_buffer container>
		void bind(container& c);

		template <byte_array type, std::size_t size>
		void bind(type(&arr)[size]);

		template <std::size_t bits, std::integral type>
		bit_stream& add(type val);
	};

	template <byte_buffer container>
	bit_stream::bit_stream(container& c) {
		bind(c);
	}

	template <byte_array type, std::size_t size>
	bit_stream::bit_stream(type(&arr)[size]) {
		bind(arr);
	}

	template <byte_buffer container>
	bit_stream bit_stream::view(container& c) {
		return bit_stream(c);
	}

	template <byte_array type, std::size_t size>
	bit_stream bit_stream::view(type(&arr)[size]) {
		return bit_stream(arr);
	}

	template <byte_buffer container>
	void bit_stream::bind(container& c) {
		bit_base::bind(c);

		reset_write();
		reset_read();
	}

	template <byte_array type, std::size_t size>
	void bit_stream::bind(type(&arr)[size]) {
		bit_base::bind(arr);

		reset_write();
		reset_read();
	}

	template <std::size_t bits, std::integral type>
	bit_stream& bit_stream::add(type val) {
		bit_out::add<bits>(val);
		return *this;
	}

}