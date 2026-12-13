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
#include "PinballLauncher.h"
#include "RecyclePlane.h"
#include "PinballObstacle.h"
#include "PinballMachine.h"

int WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
	_In_ PSTR lpCmdLine, _In_ int nCmdShow) {
	ShowCursor(FALSE);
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

	auto pinballMachine = std::make_unique<PinballMachine>(&c, &win, &scene, &shaderManager, &psoManager, &textureManager);
	pinballMachine->TeleportTo({ 0,201,-300 });
	scene.AddObject(std::move(pinballMachine));

	auto player = std::make_unique<Player>(&c, &win, &scene);
	scene.AddObject(std::move(player));
	auto ground = std::make_unique<Ground>(&c, &win, &scene, &shaderManager, &psoManager);
	scene.AddObject(std::move(ground));

	auto instancingTest = std::make_unique<TestInstancingObject>(
		&c, &win, &scene, &shaderManager, &psoManager, &textureManager);
	scene.AddObject(std::move(instancingTest));

#pragma region AddingWalls
	float wallHeight = 500;
	auto top = std::make_unique<CollisionPlane>(
		&c, &win, &scene, &shaderManager, &psoManager, "mainTop", false);
	top->TeleportTo({ 0,wallHeight,0 });
	top->SetPlaneRotation({ Vector3(1,0,0), PI });
	top->SetPlaneScale({ LEVEL_HALF_LENGTH, 1, LEVEL_HALF_LENGTH });
	scene.AddObject(std::move(top));

	auto left = std::make_unique<CollisionPlane>(
		&c, &win, &scene, &shaderManager, &psoManager, "mainLeft", false);
	left->TeleportTo({ -LEVEL_HALF_LENGTH,wallHeight / 2.f,0 });
	left->SetPlaneRotation({ Vector3(0,0,1), PI * 0.5f});
	left->SetPlaneScale({ LEVEL_HALF_LENGTH, 1, LEVEL_HALF_LENGTH });
	scene.AddObject(std::move(left));

	auto right = std::make_unique<CollisionPlane>(
		&c, &win, &scene, &shaderManager, &psoManager, "mainRight", false);
	right->TeleportTo({ LEVEL_HALF_LENGTH,wallHeight / 2.f,0 });
	right->SetPlaneRotation({ Vector3(0,0,1), -PI * 0.5f });
	right->SetPlaneScale({ LEVEL_HALF_LENGTH, 1, LEVEL_HALF_LENGTH });
	scene.AddObject(std::move(right));

	auto front = std::make_unique<CollisionPlane>(
		&c, &win, &scene, &shaderManager, &psoManager, "mainFront", false);
	front->TeleportTo({ 0,wallHeight / 2.f,-LEVEL_HALF_LENGTH });
	front->SetPlaneRotation({ Vector3(1,0,0), PI * 0.5f });
	front->SetPlaneScale({ LEVEL_HALF_LENGTH, 1, LEVEL_HALF_LENGTH });
	scene.AddObject(std::move(front));

	auto back = std::make_unique<CollisionPlane>(
		&c, &win, &scene, &shaderManager, &psoManager, "mainBack", false);
	back->TeleportTo({ 0,wallHeight / 2.f,LEVEL_HALF_LENGTH });
	back->SetPlaneRotation({ Vector3(1,0,0), -PI * 0.5f });
	back->SetPlaneScale({ LEVEL_HALF_LENGTH, 1, LEVEL_HALF_LENGTH });
	scene.AddObject(std::move(back));
#pragma endregion

	// add a slope here
	auto slope = std::make_unique<CollisionPlane>(
		&c, &win, &scene, &shaderManager, &psoManager, "slope", true);
	slope->TeleportTo({ -1000,100,0 });
	slope->SetPlaneRotation({ Vector3(0,0,1), -PI / 12.f });
	slope->SetPlaneScale({ 400, 1, 100 });
	scene.AddObject(std::move(slope));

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