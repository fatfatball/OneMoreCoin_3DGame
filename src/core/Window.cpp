#include "Window.h"

#define WINDOW_GET_X_LPARAM(lp) ((int)(short)LOWORD(lp))
#define WINDOW_GET_Y_LPARAM(lp) ((int)(short)HIWORD(lp))
Window* window;

void Window::Create(const int& windowWidth, const int& windowHeight, const std::string& windowName) {
	WNDCLASSEX wc;
	hinstance = GetModuleHandle(NULL);
	name = windowName;
	wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wc.lpfnWndProc = WndProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = hinstance;
	wc.hIcon = LoadIcon(NULL, IDI_WINLOGO);
	wc.hIconSm = wc.hIcon;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wc.lpszMenuName = NULL;
	std::wstring wname = std::wstring(windowName.begin(), windowName.end());
	wc.lpszClassName = wname.c_str();
	wc.cbSize = sizeof(WNDCLASSEX);
	RegisterClassEx(&wc);

	width = windowWidth;
	height = windowHeight;
	DWORD style = WS_OVERLAPPEDWINDOW | WS_VISIBLE;
	hwnd = CreateWindowEx(WS_EX_APPWINDOW, wname.c_str(),
		wname.c_str(), style, 0, 0,
		windowWidth, windowHeight, NULL, NULL, hinstance, this);

	window = this;

	for (int i = 0; i < 256; ++i) {
		keys[i] = false;
	}
}

void Window::ProcessMessage() {
	MSG msg;
	ZeroMemory(&msg, sizeof(MSG));
	while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}

LRESULT Window::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	switch (msg) {
	case WM_DESTROY:
		PostQuitMessage(0);
		exit(0);
		return 0;
	case WM_CLOSE:
		PostQuitMessage(0);
		exit(0);
		return 0;
	case WM_KEYDOWN:
		window->keys[(unsigned int)wParam] = true;
		return 0;
	case WM_KEYUP:
		window->keys[(unsigned int)wParam] = false;
		return 0;
	case WM_LBUTTONDOWN:
		window->UpdateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
		window->mouseButtons[0] = true;
		return 0;
	case WM_LBUTTONUP:
		window->UpdateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
		window->mouseButtons[0] = false;
		return 0;
	case WM_MOUSEMOVE:
		window->UpdateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
		return 0;
	default:
		return DefWindowProc(hwnd, msg, wParam, lParam);
	}
}

void Window::GetMouseDelta(int& dx, int& dy) {
	dx = 0;
	dy = 0;
	if (GetForegroundWindow() != hwnd) {
		return;
	}

	POINT p;
	GetCursorPos(&p);
	ScreenToClient(hwnd, &p);

	RECT rect;
	GetClientRect(hwnd, &rect);
	int centerX = (rect.right - rect.left) / 2;
	int centerY = (rect.bottom - rect.top) / 2;

	dx = p.x - centerX;
	dy = p.y - centerY;

	POINT center;
	center.x = centerX;
	center.y = centerY;
	ClientToScreen(hwnd, &center);
	SetCursorPos(center.x, center.y);
}
