#include "adapter.hpp"

#include <cstdio>
#include <windows.h>

namespace {

	const char* DEVICE_GUID = "{6E45736A-2B1B-4078-B772-B3AF2B6FDE1C}";

	enum {
		ID_CH = 101, ID_N, ID_A, ID_DELAY,
		ID_16, ID_24, ID_START, ID_STOP, ID_RESET,
		ID_INFO, ID_ERR
	};

	ucrate::device g_dev;
	ucrate::transport g_io(g_dev);
	ucrate::adapter g_adapter(g_io);

	std::uint8_t g_bit = 0;
	std::uint32_t g_errors = 0;

	void step(HWND hwnd) {
		bool is24 = SendDlgItemMessageA(hwnd, ID_24, BM_GETCHECK, 0, 0) == BST_CHECKED;
		
		std::uint8_t bits = is24 ? 24 : 16;
		if (g_bit >= bits) {
			g_bit = 0;
		}

		std::uint8_t ch = static_cast<std::uint8_t>(GetDlgItemInt(hwnd, ID_CH, nullptr, FALSE));
		std::uint8_t n = static_cast<std::uint8_t>(GetDlgItemInt(hwnd, ID_N, nullptr, FALSE));
		std::uint8_t a = static_cast<std::uint8_t>(GetDlgItemInt(hwnd, ID_A, nullptr, FALSE));

		std::uint32_t w = 1u << g_bit;
		std::uint32_t r = 0;

		int sw = -1;
		int sr = -1;

		if (is24) {
			sw = g_adapter.write24(ch, n, a, w);
			sr = g_adapter.read24(ch, n, a, r);
		}

		else {
			std::uint16_t r16 = 0;

			sw = g_adapter.write16(ch, n, a, static_cast<std::uint16_t>(w));
			sr = g_adapter.read16(ch, n, a, r16);
			
			r = r16;
		}

		if (sw < 0 || sr < 0 || r != w) {
			++g_errors;
		}

		char buf[128];

		sprintf_s(buf, "Bit %u | Write: 0x%06X (%d) | Read: 0x%06X (%d)", g_bit, w, sw, r, sr);
		SetDlgItemTextA(hwnd, ID_INFO, buf);

		sprintf_s(buf, "Errors: %u", g_errors);
		SetDlgItemTextA(hwnd, ID_ERR, buf);

		g_bit = (g_bit + 1) % bits;
	}

	LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
		if (msg == WM_CREATE) {
			auto add = [&](const char* cls, const char* txt, DWORD st, int x, int y, int w, int h, int id) {
				HWND c = CreateWindowA(cls, txt, WS_CHILD | WS_VISIBLE | st, x, y, w, h, hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
				SendMessageA(c, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
				return c;
			};

			add("STATIC", "Ch:", 0, 15, 18, 25, 20, 0);
			add("EDIT", "0", WS_BORDER | ES_NUMBER, 42, 15, 35, 22, ID_CH);
			add("STATIC", "N:", 0, 95, 18, 20, 20, 0);
			add("EDIT", "18", WS_BORDER | ES_NUMBER, 115, 15, 40, 22, ID_N);
			add("STATIC", "A:", 0, 175, 18, 20, 20, 0);
			add("EDIT", "0", WS_BORDER | ES_NUMBER, 195, 15, 40, 22, ID_A);
			add("STATIC", "ms:", 0, 255, 18, 25, 20, 0);
			add("EDIT", "200", WS_BORDER | ES_NUMBER, 282, 15, 50, 22, ID_DELAY);

			HWND r16 = add("BUTTON", "16-bit", BS_AUTORADIOBUTTON | WS_GROUP, 15, 52, 70, 22, ID_16);
			add("BUTTON", "24-bit", BS_AUTORADIOBUTTON, 90, 52, 70, 22, ID_24);
			SendMessageA(r16, BM_SETCHECK, BST_CHECKED, 0);

			add("BUTTON", "Start", 0, 175, 50, 60, 25, ID_START);
			add("BUTTON", "Stop", 0, 240, 50, 60, 25, ID_STOP);
			add("BUTTON", "Reset", 0, 305, 50, 60, 25, ID_RESET);

			add("STATIC", g_dev.is_open() ? "Device opened" : "Failed to open device", 0, 15, 90, 350, 20, ID_INFO);
			add("STATIC", "Errors: 0", 0, 15, 115, 350, 20, ID_ERR);

			return 0;
		}

		if (msg == WM_COMMAND) {
			int id = LOWORD(wp);

			if (id == ID_START && g_dev.is_open()) {
				UINT ms = GetDlgItemInt(hwnd, ID_DELAY, nullptr, FALSE);
				SetTimer(hwnd, 1, ms < 10 ? 10 : ms, nullptr);
			}

			else if (id == ID_STOP) {
				KillTimer(hwnd, 1);
			}

			else if (id == ID_RESET) {
				g_errors = g_bit = 0;
				SetDlgItemTextA(hwnd, ID_ERR, "Errors: 0");
			}

			return 0;
		}

		if (msg == WM_TIMER) {
			step(hwnd); return 0;
		}

		if (msg == WM_DESTROY) {
			PostQuitMessage(0); return 0;
		}

		return DefWindowProcA(hwnd, msg, wp, lp);
	}

}

int main() {
	g_dev.open(DEVICE_GUID);

	WNDCLASSA wc = { 0, wnd_proc, 0, 0, GetModuleHandleA(nullptr), nullptr, LoadCursorA(nullptr, IDC_ARROW), (HBRUSH)(COLOR_WINDOW + 1), nullptr, "ucrate" };
	RegisterClassA(&wc);

	HWND hwnd = CreateWindowA(wc.lpszClassName, "Running Bit Test", WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU, CW_USEDEFAULT, CW_USEDEFAULT, 395, 185, nullptr, nullptr, wc.hInstance, nullptr);
	ShowWindow(hwnd, SW_SHOWDEFAULT);

	MSG msg;
	while (GetMessageA(&msg, nullptr, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessageA(&msg);
	}
}