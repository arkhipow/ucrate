#include "transport.hpp"

#include <winusb.h>

ucrate::transport::transport(device& dev) : _dev(dev), _winusb_handle(nullptr), _in_pipe_id(0), _out_pipe_id(0) {
	if (_dev.is_open()) {
		WINUSB_INTERFACE_HANDLE handle = nullptr;

		if (WinUsb_Initialize(_dev.handle(), &handle) != FALSE) {
			_winusb_handle = handle;
			
			if (!init_pipes()) {
				close_winusb();
			}
		}
	}
}

ucrate::transport::~transport() {
	close_winusb();
}

void ucrate::transport::close_winusb() {
	if (_winusb_handle != nullptr) {
		WinUsb_Free(static_cast<WINUSB_INTERFACE_HANDLE>(_winusb_handle));
		_winusb_handle = nullptr;
	}

	_in_pipe_id = 0;
	_out_pipe_id = 0;
}

bool ucrate::transport::init_pipes() {
	auto handle = static_cast<WINUSB_INTERFACE_HANDLE>(_winusb_handle);

	USB_INTERFACE_DESCRIPTOR iface_desc = { };
	if (WinUsb_QueryInterfaceSettings(handle, 0, &iface_desc) == FALSE) {
		return false;
	}

	for (UCHAR i = 0; i < iface_desc.bNumEndpoints; ++i) {
		WINUSB_PIPE_INFORMATION pipe_info = { };

		if (WinUsb_QueryPipe(handle, 0, i, &pipe_info) != FALSE) {
			if (pipe_info.PipeType == UsbdPipeTypeBulk) {
				if (USB_ENDPOINT_DIRECTION_IN(pipe_info.PipeId)) {
					_in_pipe_id = pipe_info.PipeId;
				}

				else if (USB_ENDPOINT_DIRECTION_OUT(pipe_info.PipeId)) {
					_out_pipe_id = pipe_info.PipeId;
				}
			}
		}
	}

	if (_in_pipe_id == 0 || _out_pipe_id == 0) {
		return false;
	}

	return set_timeout(1000);
}

bool ucrate::transport::is_ready() const {
	return _dev.is_open() && _winusb_handle != nullptr && _in_pipe_id != 0 && _out_pipe_id != 0;
}

bool ucrate::transport::set_timeout(std::uint32_t timeout_ms) {
	if (!is_ready()) {
		return false;
	}

	auto handle = static_cast<WINUSB_INTERFACE_HANDLE>(_winusb_handle);
	ULONG timeout = static_cast<ULONG>(timeout_ms);

	BOOL in_ok = WinUsb_SetPipePolicy(handle, _in_pipe_id, PIPE_TRANSFER_TIMEOUT, sizeof(timeout), &timeout);
	BOOL out_ok = WinUsb_SetPipePolicy(handle, _out_pipe_id, PIPE_TRANSFER_TIMEOUT, sizeof(timeout), &timeout);

	return in_ok != FALSE && out_ok != FALSE;
}

bool ucrate::transport::write(const request& req) {
	if (!is_ready() || req.size() == 0) {
		return false;
	}

	auto handle = static_cast<WINUSB_INTERFACE_HANDLE>(_winusb_handle);
	ULONG bytes_written = 0;

	BOOL ok = WinUsb_WritePipe(handle, _out_pipe_id, const_cast<PUCHAR>(req.data()), static_cast<ULONG>(req.size()), &bytes_written, nullptr);

	return ok != FALSE && bytes_written == req.size();
}

bool ucrate::transport::read(response& resp, std::size_t size) {
	if (!is_ready() || size == 0) {
		return false;
	}

	resp.resize(size);

	auto handle = static_cast<WINUSB_INTERFACE_HANDLE>(_winusb_handle);
	ULONG bytes_read = 0;

	BOOL ok = WinUsb_ReadPipe(handle, _in_pipe_id, resp.data(), static_cast<ULONG>(size), &bytes_read, nullptr);

	if (ok == FALSE) {
		resp.resize(0);
		return false;
	}

	resp.resize(bytes_read);

	return bytes_read == size;
}

bool ucrate::transport::transfer(const request& req, response& resp, std::size_t size) {
	if (!write(req)) {
		return false;
	}

	if (size == 0) {
		resp.resize(0);
		return true;
	}

	return read(resp, size);
}