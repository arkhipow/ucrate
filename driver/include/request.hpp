#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace ucrate {

	class request {
	private:
		std::vector<std::uint8_t> _data;

	public:
		request() = default;
		explicit request(std::size_t size);

		std::uint8_t* data();
		const std::uint8_t* data() const;

		std::size_t size() const;
		void resize(std::size_t new_size);

		std::vector<std::uint8_t>& buffer();
		const std::vector<std::uint8_t>& buffer() const;
	};

}