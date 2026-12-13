#pragma once
#include "MyMath.h"
#include "Core.h"
#include "Camera.h"
#include "Window.h"

class Scene;

class BaseObject {
public:
	Transform transform; // cm for pos, rad for angle
	Transform prevTransform; // previous transform state, used for interpolation
	Window* window; // pointer to the window, used for input handling
	bool isActive; // whether the object is active and should be updated and drawn
	bool isPendingDestroy; // whether the object is pending destruction and should be removed from the scene

	Scene* scene; // pointer to the scene, used for accessing other objects and the core

	BaseObject(Window* windowPtr, Scene* scenePtr) : window(windowPtr), scene(scenePtr) {
		transform = Transform();
		prevTransform = Transform();
		isActive = true;
		isPendingDestroy = false;
	}

	virtual ~BaseObject() = default;

	virtual void Onstart() {}
	virtual void FixedUpdate(const float& dt) {}
	virtual void Update(const float& dt) {}
	virtual void OnDestroy() {}

	virtual void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) {}

	virtual void UpdatePrevStates() {
		prevTransform = transform;
	}

	virtual Matrix GetRenderMatrix(const float& alpha) {
		return Transform::Interpolate(prevTransform, transform, alpha).ToMatrix();
	}

	virtual void TeleportTo(const Vector3& pos) {
		transform.position = pos;
		prevTransform.position = pos;
	}
};