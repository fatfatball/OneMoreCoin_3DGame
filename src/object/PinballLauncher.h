#pragma once
#include "Pinball.h"
#include "BasePhysicalObject.h"
#include "ShapeSphere.h"
#include <random>
#include <memory>
#include "ShaderManager.h"
#include "Core.h"
#include "Window.h"
#include "PSOManager.h"
#include "Scene.h"
#include <string>

// instanciate a pinball when triggered
// when the collisionShape is collided, it can't launch
class PinballLauncher : public BasePhysicalObject {
public:
	Core* core;
	ShaderManager* shaderManager;
	PSOManager* psoManager;

	bool isTriggered;
	bool isCollided;
	int pinballCount;
	std::mt19937 rng;
	std::uniform_real_distribution<float> dis;

	PinballLauncher(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager) 
		: BasePhysicalObject(windowPtr, scenePtr) {
		this->core = core;
		this->shaderManager = shaderManager;
		this->psoManager = psoManager;

		isStatic = true;
		isTrigger = true;
		collisionShape = std::make_unique<ShapeSphere>(this, 10);
		isTriggered = false;
		isCollided = false;
		pinballCount = 0;
		std::mt19937 engine(std::random_device{}());
		rng = engine;
		dis = std::uniform_real_distribution<float>(0, 1);
	}

	void FixedUpdate(const float& dt) override {
		if (isTriggered) {
			isTriggered = false;
			if (!isCollided) {
				// do instancing
				std::string name = "pinball" + std::to_string(pinballCount);
				Vector4 color = {dis(rng),dis(rng),dis(rng),1};
				auto p = std::make_unique<Pinball>(core, window, scene,
					shaderManager, psoManager, name, color);
				// add some randomness in the initial pos
				p->TeleportTo(transform.position +
					Vector3{ 2.f * dis(rng) - 1.f, 2.f * dis(rng) - 1.f, 2.f * dis(rng) - 1.f });
				scene->AddObject(std::move(p));
				++pinballCount;
			}
		}

		isCollided = false;
	}

	void TriggerLaunch() {
		isTriggered = true;
	}

	void OnCollision(BasePhysicalObject* other, const Vector3& normal,
		const Vector3& position, const float& penetration) override {
		isCollided = true;
	}
};