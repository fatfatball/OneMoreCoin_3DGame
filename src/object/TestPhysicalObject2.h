#pragma once
#include "BasePhysicalObject.h"
#include "MyMath.h"
#include "Sphere.h"
#include "Core.h"

class TestPhysicalObject2 : public BasePhysicalObject {
public:
	Sphere sphere;
	Core* core;

	TestPhysicalObject2(Core* core, Window* windowPtr, Scene* scenePtr, ShaderManager* shaderManager,
		PSOManager* psoManager) : BasePhysicalObject(windowPtr, scenePtr) {
		this->core = core;
		sphere.Create(core, shaderManager, psoManager);
		mass = 1.0f;
		velocityDamping = 0.5f;
		collisionShape = std::make_unique<CollisionShapeSphere>(this, 1);
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		sphere.Draw(core, camera, renderMatrix);
	}

	void OnCollision(BasePhysicalObject* other, const Vector3& normal, const Vector3& position) override {
		transform.scale = { 2,2,2 };
	}
};