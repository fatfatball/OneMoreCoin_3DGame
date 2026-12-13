#pragma once
#include "CollisionPlane.h"
#include "BaseObject.h"
#include "RecyclePlane.h"
#include "Pinball.h"
#include "PinballLauncher.h"
#include "PinballObstacle.h"
#include "Constants.h"
#include <memory>
#include "Scene.h"
#include "Core.h"
#include <vector>
#include "Window.h"
#include "ShaderManager.h"
#include "PSOManager.h"
#include "PinballTrigger.h"

// consists of a full set of objects
// shell, pinbal launcher, obstacles, collect-destroy, button.
class PinballMachine : public BaseObject {
public:
	Core* core;
	ShaderManager* shaderManager;
	PSOManager* psoManager;
	TextureManager* textures;

	PinballMachine(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager, TextureManager* textures)
		: BaseObject(windowPtr, scenePtr) {
		this->core = core;
		this->shaderManager = shaderManager;
		this->psoManager = psoManager;
		this->textures = textures;
	}

	void Onstart() override {
		float halfX = 200;
		float halfY = 200;
		float halfZ = PINBALL_MACHINE_THICKNESS / 2.f;

		auto front = std::make_unique<CollisionPlane>(
			core, window, scene, shaderManager, psoManager, "front", false);
		front->TeleportTo(transform.position + Vector3{0, 0, halfZ});
		front->SetPlaneScale({ halfX, 1, halfY });
		front->SetPlaneRotation({ Vector3(1,0,0), -PI * 0.5f });
		scene->AddObject(std::move(front));

		auto back = std::make_unique<CollisionPlane>(
			core, window, scene, shaderManager, psoManager, "back", true);
		back->TeleportTo(transform.position + Vector3{ 0, 0, -halfZ });
		back->SetPlaneScale({ halfX, 1, halfY });
		back->SetPlaneRotation({ Vector3(1,0,0), PI * 0.5f });
		scene->AddObject(std::move(back));

		auto bottom = std::make_unique<RecyclePlane>(
			core, window, scene, shaderManager, psoManager, true);
		bottom->TeleportTo(transform.position + Vector3{ 0, -halfY, 0 });
		bottom->SetPlaneScale({ halfX, 1, halfZ });
		bottom->SetPlaneRotation({});
		scene->AddObject(std::move(bottom));

		auto up = std::make_unique<CollisionPlane>(
			core, window, scene, shaderManager, psoManager, "up", true);
		up->TeleportTo(transform.position + Vector3{ 0, halfY, 0 });
		up->SetPlaneScale({ halfX, 1, halfZ });
		up->SetPlaneRotation({ Vector3(1,0,0), PI});
		scene->AddObject(std::move(up));

		auto left = std::make_unique<CollisionPlane>(
			core, window, scene, shaderManager, psoManager, "left", true);
		left->TeleportTo(transform.position + Vector3{ -halfX, 0, 0 });
		left->SetPlaneScale({ halfY, 1, halfZ });
		left->SetPlaneRotation({ Vector3(0,0,1), -PI * 0.5f });
		scene->AddObject(std::move(left));

		auto right = std::make_unique<CollisionPlane>(
			core, window, scene, shaderManager, psoManager, "right", true);
		right->TeleportTo(transform.position + Vector3{ halfX, 0, 0 });
		right->SetPlaneScale({ halfY, 1, halfZ });
		right->SetPlaneRotation({ Vector3(0,0,1), PI * 0.5f });
		scene->AddObject(std::move(right));

		auto launcher = std::make_unique<PinballLauncher>(
			core, window, scene, shaderManager, psoManager);
		launcher->TeleportTo(transform.position + Vector3{ 0, halfY - 15.f, 0 });
		PinballLauncher* launcherPtr = launcher.get();
		scene->AddObject(std::move(launcher));

		auto trigger = std::make_unique<PinballTrigger>(
			core, window, scene, shaderManager, psoManager, textures);
		trigger->launcher = launcherPtr;
		trigger->TeleportTo(transform.position + Vector3{ 0, -170, 200 });
		trigger->transform.rotation = { Vector3(0,1,0), PI };
		trigger->prevTransform.rotation = trigger->transform.rotation;
		scene->AddObject(std::move(trigger));

		int rows = 6;
		float spacingX = 60.25;
		float spacingY = 50;
		float topY = 135;
		int obstacleInd = 0;

		for (int row = 0; row < rows; ++row) {
			int count = row + 1;
			float y = topY - row * spacingY;
			for (int i = 0; i < count; ++i) {
				float x = (i - (count - 1) * 0.5f) * spacingX;
				std::string name = "obstacle" + std::to_string(obstacleInd);
				auto obstacle = std::make_unique<PinballObstacle>(
					core, window, scene, shaderManager, psoManager, name);
				obstacle->TeleportTo(transform.position + Vector3{ x,y,0 });
				obstacle->transform.rotation = {Vector3(1,0,0), PI * 0.5f};
				scene->AddObject(std::move(obstacle));
				++obstacleInd;
			}
		}
	}
};