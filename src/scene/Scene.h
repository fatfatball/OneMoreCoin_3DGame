#pragma once
#include <vector>
#include "BaseObject.h"
#include <memory>
#include "Core.h"
#include "Camera.h"
#include "Window.h"

class Scene {
public:
	std::vector<std::unique_ptr<BaseObject>> objects;

	Core* core; // pointer to the core, used for rendering
	Camera camera; // used for rendering
	Window* window;
	bool& running;

	Scene(Core* core, Window* window, bool& running) : core(core), window(window), running(running) {
		camera = Camera();
	}

	~Scene() {
		for (auto& obj : objects) {
			obj->OnDestroy();
		}
	}

	void FixedUpdate(const float& dt) {
		for (auto& obj : objects) {
			if (obj->isActive && !obj->isPendingDestroy) {
				obj->UpdatePrevStates();
				obj->FixedUpdate(dt);
			}
		}
	}

	void Update(const float& dt) {
		for (auto& obj : objects) {
			if (obj->isActive && !obj->isPendingDestroy) {
				obj->Update(dt);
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
				objects[i]->OnDestroy();
				objects.erase(objects.begin() + i);
			}
		}
	}

	void Draw(const float& alpha) {
		core->BeginFrame();
		core->BeginRenderPass();

		Matrix renderMatrix;
		for (auto& obj : objects) {
			if (obj->isActive && !obj->isPendingDestroy) {
				renderMatrix = obj->GetRenderMatrix(alpha);
				obj->Draw(core, &camera, renderMatrix);
			}
		}

		core->FinishFrame();
	}

	void AddObject(std::unique_ptr<BaseObject> obj) {
		auto p = obj.get();
		objects.push_back(std::move(obj));
		p->Onstart();
	}
};