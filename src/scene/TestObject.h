#pragma once
#include "BaseObject.h"
#include "StaticMesh.h"
#include "Window.h"
#include "Core.h"
#include "Scene.h"
#include "MyMath.h"

class TestObject : public BaseObject {
public:
	StaticMesh staticMesh;
	Core* core;
	float time;

	TestObject(Core* core, Window* windowPtr, Scene* scenePtr, ShaderManager* shaderManager, PSOManager* psoManager, TextureManager* textureManager) : BaseObject(windowPtr, scenePtr) {
		this->core = core;
		staticMesh.Create(core, "./Models/Containers.gem", shaderManager, psoManager, textureManager);
		time = 0;
		transform = Matrix::GetScalingMatrix(0.02f, 0.02f, 0.02f);
	}

	void Update(const float& dt) override {
		time = MyMath::WarpAngle(time + dt);
		scene->camera.globalPosition = Vector3(11 * cos(time), 5, 11 * sin(time));
	}

	void Draw(Core* core, const Camera* camera) override {
		staticMesh.Draw(core, camera, transform);
	}
};