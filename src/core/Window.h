#pragma once
#include <Windows.h>
#include <string>

class Window {
public:
	HWND hwnd;
	HINSTANCE hinstance;	
	int width, height;
	std::string name;
	bool keys[256];
	int mouseX = 0;
	int mouseY = 0;
	bool mouseButtons[3] = { false, false, false };

	void Create(const int& windowWidth, const int& windowHeight, const std::string& windowName);
	void ProcessMessage();
	static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

	void UpdateMouse(const int& x, const int& y) {
		mouseX = x;
		mouseY = y;
	}

	void GetMouseDelta(int& dx, int& dy);
};