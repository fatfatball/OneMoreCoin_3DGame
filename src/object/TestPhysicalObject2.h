#pragma once
#include "BasePhysicalObject.h"
#include "MyMath.h"
#include "Cube.h"
#include "Core.h"
#include "ShapeSphere.h"

class TestPhysicalObject2 : public BasePhysicalObject {
public:
	Cube mesh;
	Core* core;

	TestPhysicalObject2(Core* core, Window* windowPtr, Scene* scenePtr, ShaderManager* shaderManager,
		PSOManager* psoManager) : BasePhysicalObject(windowPtr, scenePtr) {
		this->core = core;
		mesh.Create(core, shaderManager, psoManager, "cube2");
		mass = 1.0f;
		velocityDamping = 0.5f;
		collisionShape = std::make_unique<ShapeSphere>(this, 1);
		isStatic = true;
	}

	~TestPhysicalObject2() {
		mesh.CleanUp();
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		mesh.Draw(core, camera, renderMatrix);
	}
};