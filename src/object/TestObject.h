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
		TextureManager* textures, const std::string& name)
		: BaseObject(windowPtr, scenePtr) {
		this->core = core;
		mesh.Create(core, "./Models/banana1.gem", shaderManager, psoManager, textures, name,
			"./shaders/MeshVertexShader.txt", "./shaders/AlphaTestPS.txt");
	}

	~TestObject() {
		mesh.CleanUp();
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		mesh.Draw(core, camera, renderMatrix);
	}
};