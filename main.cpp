#include "MyMath.h"
#include <Windows.h>
#include "Window.h"
#include "Core.h" 
#include "StaticMesh.h"
#include "TextureManager.h"
#include "PSOManager.h"
#include "ShaderManager.h"

int WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
	_In_ PSTR lpCmdLine, _In_ int nCmdShow) {
	Window win;
	win.Create(1024, 768, "MyWindow");
	Core c;
	c.Create(win.hwnd, win.width, win.height);
	ShaderManager shaderManager;
	PSOManager psoManager;
	TextureManager textureManager;

	StaticMesh staticMesh;
	staticMesh.Create(&c, "./Models/Containers.gem", &shaderManager, &psoManager, &textureManager);
	Timer timer;

	while (true) {
		c.BeginFrame();

		float dt = timer.dt();
		staticMesh.Draw(&c, dt);

		win.ProcessMessage();
		if (win.keys[VK_ESCAPE] == 1) {
			break;
		}
		c.FinishFrame();
	}
	c.FlushGraphicsQueue();

	staticMesh.CleanUp();
	shaderManager.Release();
	psoManager.Release();
	textureManager.Release();
	c.CleanUp();
	DestroyWindow(win.hwnd);
}