#pragma once
#include "Pinball.h"
#include "ShapePlane.h"
#include "Plane.h"
#include "Core.h"
#include "Scene.h"
#include <memory>

class RecyclePlane : public BasePhysicalObject {
public:
	Core* core;
	std::unique_ptr<Plane> mesh;
	ShapePlane* collisionPlane;
	bool isVisible;

	RecyclePlane(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager, bool visible = false)
		: BasePhysicalObject(windowPtr, scenePtr) {
		this->core = core;
		isVisible = visible;
		if (visible) {
			mesh = std::make_unique<Plane>();
			mesh->Create(core, shaderManager, psoManager, "recyclePlane", Vector4(0.3, 0.3, 0.7, 1));
		}

		mass = 1.0f;
		isStatic = true;
		auto ptr = std::make_unique<ShapePlane>(this);
		collisionPlane = ptr.get();
		collisionShape = std::move(ptr);
		transform.scale = { 1,1,1 };
		transform.position = { 0,0,0 };
		prevTransform = transform;
	}

	~RecyclePlane() {
		if (isVisible) {
			mesh->CleanUp();
		}
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		if (isVisible) {
			mesh->Draw(core, camera, renderMatrix);
		}
	}

	void SetPlaneScale(const Vector3& scale) {
		transform.scale = scale;
		prevTransform.scale = scale;
		//collisionPlane->scale = scale;
	}

	void SetPlaneRotation(const Quaternion& q) {
		transform.rotation = q;
		prevTransform.rotation = q;
		//collisionPlane->rotation = q;
	}

	void OnCollision(BasePhysicalObject* other, const Vector3& normal,
		const Vector3& position, const float& penetration) override {
		if (auto pinbal = dynamic_cast<Pinball*>(other)) {
			other->isPendingDestroy = true;
			other->isActive = false;
		}
	}
};