#pragma once
#include "BasePhysicalObject.h"
#include "MyMath.h"
#include "Sphere.h"
#include "Core.h"
#include "CollisionShapeSphere.h"

class TestPhysicalObject : public BasePhysicalObject {
public:
	Sphere sphere;
	Core* core;
	float inputForceMagnitude;

	TestPhysicalObject(Core* core, Window* windowPtr, Scene* scenePtr, ShaderManager* shaderManager,
		PSOManager* psoManager) : BasePhysicalObject(windowPtr, scenePtr) {
		this->core = core;
		sphere.Create(core, shaderManager, psoManager);
		mass = 1.0f;
		inputForceMagnitude = 10.0f;
		velocityDamping = 0.5f;
		collisionShape = std::make_unique<CollisionShapeSphere>(this, 1);
	}

	void FixedUpdate(const float& dt) override {
		Vector3 inputForce(0, 0, 0);
		if (window->keys['W'] == 1) {
			inputForce.z += 1;
		}
		if (window->keys['S'] == 1) {
			inputForce.z -= 1;
		}
		if (window->keys['A'] == 1) {
			inputForce.x -= 1;
		}
		if (window->keys['D'] == 1) {
			inputForce.x += 1;
		}

		if (inputForce.Length() > 0.1f) {
			physicState.force = inputForce.Normalize() * inputForceMagnitude;
		}
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		sphere.Draw(core, camera, renderMatrix);
	}

	void OnCollision(BasePhysicalObject* other, const Vector3& normal, const Vector3& position) override {
		transform.scale = { 2,2,2 };
	}
};