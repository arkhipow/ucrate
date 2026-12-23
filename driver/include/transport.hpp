#pragma once

#include "device.hpp"
#include "request.hpp"
#include "response.hpp"

#include <cstddef>
#include <cstdint>

namespace ucrate {

	class transport {
	private:
		device& _dev;
		void* _winusb_handle;
		std::uint8_t _in_pipe_id;
		std::uint8_t _out_pipe_id;

		bool init_pipes();
		void close_winusb();

	public:
		explicit transport(device& dev);
		~transport();

		transport(const transport&) = delete;
		transport& operator=(const transport&) = delete;

		bool is_ready() const;
		bool set_timeout(std::uint32_t timeout_ms);

		bool write(const request& req);
		bool read(response& resp, std::size_t expected_size);
		bool transfer(const request& req, response& resp, std::size_t expected_reply_size);
	};

}