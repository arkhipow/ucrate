#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>

namespace ucrate {

	template <typename container>
	concept byte_buffer = requires(container & c) {
		typename container::value_type;

		requires std::is_trivially_copyable_v<typename container::value_type>;
		requires !std::is_const_v<std::remove_pointer_t<decltype(c.data())>>;

		{ c.data() } -> std::convertible_to<void*>;
		{ c.size() } -> std::convertible_to<std::size_t>;
	};

	template <typename T>
	concept byte_array = std::is_trivially_copyable_v<T> && !std::is_const_v<T>;

	class bit_base {
	protected:
		std::uint8_t* _data;
		std::size_t _bytes;

	public:
		bit_base();

		template <byte_buffer container>
		void bind(container& c);

		template <byte_array type, std::size_t size>
		void bind(type(&arr)[size]);
	};

	template <byte_buffer container>
	void bit_base::bind(container& c) {
		_data = reinterpret_cast<std::uint8_t*>(c.data());
		_bytes = c.size() * sizeof(typename container::value_type);
	}

	template <byte_array type, std::size_t size>
	void bit_base::bind(type(&arr)[size]) {
		_data = reinterpret_cast<std::uint8_t*>(arr);
		_bytes = size * sizeof(type);
	}

}