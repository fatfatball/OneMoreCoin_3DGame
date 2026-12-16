#pragma once
#include <vector>
#include "BaseObject.h"
#include <memory>
#include "Core.h"
#include "Camera.h"
#include "Window.h"
#include "BasePhysicalObject.h"
#include "PhysicsWorld.h"
#include "Lighting.h"
#include "Skybox.h"

class Scene {
public:
	std::vector<std::unique_ptr<BaseObject>> objects;
	PhysicsWorld physicsWorld; // to manage all physical objects in the scene

	Core* core; // pointer to the core, used for rendering
	Camera camera; // used for rendering
	Window* window;
	ShaderManager* shaderManager;
	PSOManager* psoManager;
	TextureManager* textureManager;
	bool& running;

	Lighting light;
	Skybox skybox;

	Scene(Core* core, Window* window, bool& running, ShaderManager* shaderManager,
	PSOManager* psoManager, TextureManager* textureManager) 
		: core(core), window(window), running(running), shaderManager(shaderManager),
		psoManager(psoManager), textureManager(textureManager) {
		camera = Camera();
		skybox.Create(core, "", shaderManager, psoManager, textureManager, "Skybox");
	}

	~Scene() {
		for (auto& obj : objects) {
			obj->OnDestroy();
		}
	}

	void FixedUpdate(const float& dt) {
		int size = objects.size();
		for (int i = 0; i < size; ++i) {
			if (!objects[i]->isActive || objects[i]->isPendingDestroy) {
				continue;
			}
			objects[i]->UpdatePrevStates();
			objects[i]->FixedUpdate(dt);
		}

		// update physics world here.
		physicsWorld.FixedUpdate(dt);
	}

	void Update(const float& dt) {
		int size = objects.size();
		for (int i = 0; i < size; ++i) {
			if (objects[i]->isActive && !objects[i]->isPendingDestroy) {
				objects[i]->Update(dt);
			}
		}

		window->ProcessMessage();
		if (window->keys[VK_ESCAPE] == 1) {
			running = false;
		}
	}

	void RecycleObjects() {
		int size = objects.size();
		for (int i = size - 1; i >= 0; --i) {
			if (objects[i]->isPendingDestroy) {
				// if it's a physical object, remove it from the physics world
				if (auto physObj = dynamic_cast<BasePhysicalObject*>(objects[i].get())) {
					physicsWorld.RemovePhysicalObject(physObj);
				}
				objects[i]->OnDestroy();
				objects.erase(objects.begin() + i);
			}
		}
	}

	void Draw(const float& alpha) {
		core->BeginFrame();
		core->BeginRenderPass();

		core->SetLighting(light.BuildLightingConstants(camera.globalPosition));

		Matrix renderMatrix;
		for (auto& obj : objects) {
			if (obj->isActive && !obj->isPendingDestroy) {
				renderMatrix = obj->GetRenderMatrix(alpha);
				obj->Draw(core, &camera, renderMatrix);
			}
		}
		// the renderMatrix here is useless
		skybox.Draw(core, &camera, renderMatrix);

		core->FinishFrame();
	}

	void AddObject(std::unique_ptr<BaseObject>&& obj) {
		auto p = obj.get();
		objects.push_back(std::move(obj));
		if (auto physObj = dynamic_cast<BasePhysicalObject*>(p)) {
			physicsWorld.AddPhysicalObject(physObj);
		}
		p->Onstart();
	}
};