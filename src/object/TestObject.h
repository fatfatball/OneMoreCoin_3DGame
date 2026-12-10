#pragma once
#include "BaseObject.h"
#include "Window.h"
#include "Core.h"
#include "Scene.h"
#include "MyMath.h"
#include "StaticMesh.h"

class TestObject : public BaseObject {
public:
	StaticMesh mesh;
	Core* core;

	TestObject(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager,
		TextureManager* textures)
		: BaseObject(windowPtr, scenePtr) {
		this->core = core;
		mesh.Create(core, "./Models/banana1.gem", shaderManager, psoManager, textures, "TestStaticMesh",
			"./shaders/MeshVertexShader.txt", "./shaders/AlphaTestPS.txt");
		transform.scale = { 0.03f, 0.03f, 0.03f };
	}

	~TestObject() {
		mesh.CleanUp();
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		mesh.Draw(core, camera, renderMatrix);
	}
};