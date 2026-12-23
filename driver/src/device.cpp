#include "device.hpp"

#include <cstdint>
#include <objbase.h>
#include <setupapi.h>

ucrate::device::device() : _handle(INVALID_HANDLE_VALUE) {

}

ucrate::device::device(const std::string& guid) : _handle(INVALID_HANDLE_VALUE) {
	open(guid);
}

ucrate::device::~device() {
	close();
}

ucrate::device::device(device&& other) noexcept : _handle(other._handle), _device_path(std::move(other._device_path)) {
	other._handle = INVALID_HANDLE_VALUE;
}

ucrate::device& ucrate::device::operator=(device&& other) noexcept {
	if (this != &other) {
		close();

		_handle = other._handle;
		_device_path = std::move(other._device_path);

		other._handle = INVALID_HANDLE_VALUE;
	}

	return *this;
}

std::vector<std::string> ucrate::device::enumerate(const std::string& guid) {
	std::vector<std::string> paths;

	std::string formatted = guid;
	if (!formatted.empty() && formatted.front() != '{') {
		formatted = "{" + formatted + "}";
	}

	std::wstring wide_guid(formatted.begin(), formatted.end());

	GUID interface_guid = {};
	if (CLSIDFromString(wide_guid.c_str(), &interface_guid) != NOERROR) {
		return paths;
	}

	HDEVINFO dev_info = SetupDiGetClassDevsA(&interface_guid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);

	if (dev_info == INVALID_HANDLE_VALUE) {
		return paths;
	}

	SP_DEVICE_INTERFACE_DATA interface_data = {};
	interface_data.cbSize = sizeof(SP_DEVICE_INTERFACE_DATA);

	for (DWORD index = 0; SetupDiEnumDeviceInterfaces(dev_info, nullptr, &interface_guid, index, &interface_data); ++index) {
		DWORD required_size = 0;
		SetupDiGetDeviceInterfaceDetailA(dev_info, &interface_data, nullptr, 0, &required_size, nullptr);

		if (required_size == 0) {
			continue;
		}

		std::vector<std::uint8_t> detail_buffer(required_size);
		auto* detail_data = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_A*>(detail_buffer.data());
		detail_data->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_A);

		if (SetupDiGetDeviceInterfaceDetailA(dev_info, &interface_data, detail_data, required_size, nullptr, nullptr)) {
			paths.emplace_back(detail_data->DevicePath);
		}
	}

	SetupDiDestroyDeviceInfoList(dev_info);
	return paths;
}

bool ucrate::device::open(const std::string& guid) {
	close();

	auto paths = enumerate(guid);
	if (paths.empty()) {
		return false;
	}

	return open_path(paths.front());
}

bool ucrate::device::open_path(const std::string& path) {
	close();

	HANDLE h = CreateFileA(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, nullptr);

	if (h == INVALID_HANDLE_VALUE) {
		return false;
	}

	_handle = h;
	_device_path = path;

	return true;
}

void ucrate::device::close() {
	if (_handle != INVALID_HANDLE_VALUE) {
		CloseHandle(_handle);
		_handle = INVALID_HANDLE_VALUE;
	}

	_device_path.clear();
}

bool ucrate::device::is_open() const {
	return _handle != INVALID_HANDLE_VALUE;
}

HANDLE ucrate::device::handle() const {
	return _handle;
}

const std::string& ucrate::device::path() const {
	return _device_path;
}