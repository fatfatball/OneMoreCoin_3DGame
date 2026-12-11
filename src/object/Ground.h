#pragma once
#include "ShapePlane.h"
#include "BasePhysicalObject.h"
#include "Plane.h"
#include "Core.h"
#include "Scene.h"

class Ground : public BasePhysicalObject {
public:
	Core* core;
	Plane mesh;

	Ground(Core* core, Window* windowPtr, Scene* scenePtr, 
		ShaderManager* shaderManager, PSOManager* psoManager)
		: BasePhysicalObject(windowPtr, scenePtr) {
		this->core = core;
		mesh.Create(core, shaderManager, psoManager, "ground");
		mass = 1.0f;
		isStatic = true;
		auto ptr = std::make_unique<ShapePlane>(this);
		ptr->scale = { 2000,1,2000 };
		collisionShape = std::move(ptr);
		transform.scale = { 2000,1,2000 };
		transform.position = { 0,0,0 };
	}

	~Ground() {
		mesh.CleanUp();
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		mesh.Draw(core, camera, renderMatrix);
	}
};