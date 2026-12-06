#pragma once
#include "MyMath.h"
#include "Core.h"
#include "Camera.h"
#include "Window.h"

class Scene;

struct Transform {
	Vector3 position;
	Quaternion rotation; // rotation should always be normalized
	Vector3 scale;
	Transform() : position(0, 0, 0), rotation(0, 0, 0, 1), scale(1, 1, 1) {}

	Matrix ToMatrix() const {
		Matrix translationMatrix = Matrix::GetTranslationMatrix(position.x, position.y, position.z);
		Matrix rotationMatrix = rotation.ToMatrix();
		Matrix scaleMatrix = Matrix::GetScalingMatrix(scale.x, scale.y, scale.z);
		return translationMatrix * rotationMatrix * scaleMatrix;
	}

	static Transform Interpolate(const Transform& a, const Transform& b, float t) {
		Transform result;
		result.position = a.position * (1 - t) + b.position * t;
		result.rotation = Quaternion::Slerp(a.rotation, b.rotation, t).Normalize();
		result.scale = a.scale * (1 - t) + b.scale * t;
		return result;
	}
};

class BaseObject {
public:
	Transform transform;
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

	Matrix GetRenderMatrix(const float& alpha) const {
		return Transform::Interpolate(prevTransform, transform, alpha).ToMatrix();
	}

	void TeleportTo(const Vector3& pos) {
		transform.position = pos;
		prevTransform.position = pos;
	}
};