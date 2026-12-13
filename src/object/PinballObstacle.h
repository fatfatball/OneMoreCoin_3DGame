#pragma once
#include "BasePhysicalObject.h"
#include "Cylinder.h"
#include "ShaderManager.h"
#include "Core.h"
#include "Window.h"
#include "PSOManager.h"
#include "ShapeSphere.h"
#include "Constants.h"

class PinballObstacle : public BasePhysicalObject {
public:
	Cylinder mesh;
	Core* core;

	PinballObstacle(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager,
		const std::string& name)
		: BasePhysicalObject(windowPtr, scenePtr) {
		mesh.Create(core, shaderManager, psoManager, name);
		this->core = core;
		mass = 1.0f;
		velocityDamping = 1.f;
		collisionShape = std::make_unique<ShapeSphere>(this, 5);
		transform.scale = { 5,PINBALL_MACHINE_THICKNESS / 2.1f,5 };
		prevTransform.scale = { 5,PINBALL_MACHINE_THICKNESS / 2.1f,5 };
		isStatic = true;
	}

	~PinballObstacle() {
		mesh.CleanUp();
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		mesh.Draw(core, camera, renderMatrix);
	}
};