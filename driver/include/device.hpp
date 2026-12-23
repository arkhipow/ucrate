#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>

#include <string>
#include <vector>

namespace ucrate {

	class device {
	private:
		HANDLE _handle;
		std::string _device_path;

	public:
		device();
		explicit device(const std::string& guid);
		~device();

		device(const device&) = delete;
		device& operator=(const device&) = delete;

		device(device&& other) noexcept;
		device& operator=(device&& other) noexcept;

		bool open(const std::string& guid);
		bool open_path(const std::string& path);
		void close();

		bool is_open() const;
		HANDLE handle() const;
		const std::string& path() const;

		static std::vector<std::string> enumerate(const std::string& guid);
	};

}