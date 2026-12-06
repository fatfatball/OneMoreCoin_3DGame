#include "MyMath.h"
#include <Windows.h>
#include "Window.h"
#include "Core.h" 
#include "TextureManager.h"
#include "PSOManager.h"
#include "ShaderManager.h"
#include "Constants.h"
#include "Scene.h"
#include "TestPhysicalObject.h"
#include "TestPhysicalObject2.h"

int WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
	_In_ PSTR lpCmdLine, _In_ int nCmdShow) {
	SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_SYSTEM_AWARE);
	bool running = true;
	Window win;
	win.Create(1920, 1080, "MyWindow");
	Core c;
	c.Create(win.hwnd, win.width, win.height);
	ShaderManager shaderManager;
	PSOManager psoManager;
	TextureManager textureManager;
	Scene scene(&c, &win, running);

	auto testObject = std::make_unique<TestPhysicalObject>(&c, &win, &scene, &shaderManager, &psoManager);
	scene.AddObject(std::move(testObject));
	auto testObject2 = std::make_unique<TestPhysicalObject2>(&c, &win, &scene, &shaderManager, &psoManager);
	testObject2->TeleportTo({ 5,0,0 });
	scene.AddObject(std::move(testObject2));

	float frameTime;
	float frameTimeAccumulator = 0;
	int frameCounter = 0;
	float frameTimeCounter = 0;
	int fpsCount = 0;

	Timer loopTimer;
	while (running) {
		frameTime = loopTimer.dt();

#pragma region PerformanceDetect
		frameTimeCounter += frameTime;
		if (frameTimeCounter > 1.0f) {
			fpsCount = frameCounter / frameTimeCounter;
			frameTimeCounter = 0;
			frameCounter = 0;
		}
		frameCounter += 1;
#pragma endregion
		if (frameTime > 0.1f) { // to avoid enormous dt
			frameTime = 0.1f;
		}
		frameTimeAccumulator += frameTime;

		while (frameTimeAccumulator >= FIXED_DELTATIME) {
			// traverse the fixed_updated objects
			// store the previous state
			// update the current state using FIXED_DELTATIME
			scene.FixedUpdate(FIXED_DELTATIME);
			frameTimeAccumulator -= FIXED_DELTATIME;
		}
		// traverse the objects, update them by frameTime
		scene.Update(frameTime);

		scene.Draw(frameTimeAccumulator / FIXED_DELTATIME);
	}

	c.FlushGraphicsQueue();

	shaderManager.Release();
	psoManager.Release();
	textureManager.Release();
	c.CleanUp();
	DestroyWindow(win.hwnd);
}