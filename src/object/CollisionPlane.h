#pragma once
#include "ShapePlane.h"
#include "BasePhysicalObject.h"
#include "Plane.h"
#include "Core.h"
#include "Scene.h"
#include <memory>
#include <string>

class CollisionPlane : public BasePhysicalObject {
public:
	Core* core;
	std::unique_ptr<Plane> mesh;
	ShapePlane* collisionPlane;
	bool isVisible;

	CollisionPlane(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager, const std::string& name, bool visible = false)
		: BasePhysicalObject(windowPtr, scenePtr) {
		this->core = core;
		isVisible = visible;
		if (visible) {
			mesh = std::make_unique<Plane>();
			mesh->Create(core, shaderManager, psoManager, name, Vector4(0.7, 0.7, 0.7, 1));
		}
		
		mass = 1.0f;
		isStatic = true;
		auto ptr = std::make_unique<ShapePlane>(this);
		//ptr->scale = { 1,1,1 };
		collisionPlane = ptr.get();
		collisionShape = std::move(ptr);
		transform.scale = { 1,1,1 };
		transform.position = { 0,0,0 };
		prevTransform = transform;
	}

	~CollisionPlane() {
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
};