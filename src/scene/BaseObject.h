#pragma once
#include "MyMath.h"
#include "Core.h"
#include "Camera.h"
#include "Window.h"

class Scene;

class BaseObject {
public:
	Matrix transform;
	Window* window; // pointer to the window, used for input handling
	bool isActive; // whether the object is active and should be updated and drawn
	bool isPendingDestroy; // whether the object is pending destruction and should be removed from the scene

	Scene* scene; // pointer to the scene, used for accessing other objects and the core

	BaseObject(Window* windowPtr, Scene* scenePtr) : window(windowPtr), scene(scenePtr) {
		transform = Matrix(1);
		isActive = true;
		isPendingDestroy = false;
	}

	virtual ~BaseObject() {}

	virtual void Onstart() {}
	virtual void FixedUpdate(const float& dt) {}
	virtual void Update(const float& dt) {}
	virtual void OnDestroy() {}

	virtual void Draw(Core* core, const Camera* camera) {}
};