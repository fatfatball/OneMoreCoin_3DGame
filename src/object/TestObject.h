#pragma once
#include "BaseObject.h"
#include "Window.h"
#include "Core.h"
#include "Scene.h"
#include "MyMath.h"
#include "Sphere.h"

class TestObject : public BaseObject {
public:
	Sphere sphere;
	Core* core;

	TestObject(Core* core, Window* windowPtr, Scene* scenePtr, ShaderManager* shaderManager, PSOManager* psoManager)
		: BaseObject(windowPtr, scenePtr) {
		this->core = core;
		sphere.Create(core, shaderManager, psoManager);
	}

	void FixedUpdate(const float& dt) override {
		if (window->keys['W'] == 1) {
			transform.position.z += dt;
		}
		if (window->keys['S'] == 1) {
			transform.position.z -= dt;
		}
		if (window->keys['A'] == 1) {
			transform.position.x -= dt;
		}
		if (window->keys['D'] == 1) {
			transform.position.x += dt;
		}
		if (window->keys['Q'] == 1) {
			transform.rotation = Quaternion(Vector3(0, 1, 0), dt) * transform.rotation;
		}
		if (window->keys['E'] == 1) {
			transform.rotation = Quaternion(Vector3(0, 1, 0), -dt) * transform.rotation;
		}
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		sphere.Draw(core, camera, renderMatrix);
	}
};