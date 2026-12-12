#include "MyMath.h"
#include <Windows.h>
#include "Window.h"
#include "Core.h" 
#include "TextureManager.h"
#include "PSOManager.h"
#include "ShaderManager.h"
#include "Constants.h"
#include "Scene.h"
#include "TestInstancingObject.h"
#include "Player.h"
#include "Ground.h"
#include "CollisionPlane.h"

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
	Scene scene(&c, &win, running, &shaderManager, &psoManager, &textureManager);

	auto testObject = std::make_unique<CollisionPlane>(&c, &win, &scene, &shaderManager, &psoManager, true);
	testObject->TeleportTo({ 200,50,200 });
	testObject->SetPlaneScale({ 100,1,100 });
	testObject->SetPlaneRotation({Vector3(1,0,0), PI / 4.f});
	scene.AddObject(std::move(testObject));

	auto player = std::make_unique<Player>(&c, &win, &scene);
	scene.AddObject(std::move(player));
	auto ground = std::make_unique<Ground>(&c, &win, &scene, &shaderManager, &psoManager);
	scene.AddObject(std::move(ground));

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