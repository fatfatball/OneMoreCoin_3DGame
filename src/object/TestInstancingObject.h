#pragma once
#include "BaseObject.h"
#include "Window.h"
#include "Core.h"
#include "Scene.h"
#include "MyMath.h"
#include "StaticMesh.h"
#include "InstancingStaticMesh.h"

class TestInstancingObject : public BaseObject {
public:
	InstancingStaticMesh mesh;
	Core* core;

	TestInstancingObject(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager,
		TextureManager* textures)
		: BaseObject(windowPtr, scenePtr) {
		this->core = core;
		mesh.Create(core, "./Models/banana1.gem", shaderManager, psoManager, textures, "Test",
			"./shaders/InstancingStaticVs.txt", "./shaders/AlphaTestPS.txt");
		std::vector<INSTANCE> instances;
		instances.push_back({ Matrix::GetIdentity()});
		instances.push_back({ Matrix::GetTranslationMatrix(500,0,0) });
		mesh.SetInstances(core, instances);
		//transform.scale = { 0.02f, 0.02f, 0.02f };
	}

	~TestInstancingObject() {
		mesh.CleanUp();
	}

	void FixedUpdate(const float& dt) override {
		if (window->keys['W'] == 1) {
			transform.position.z += dt;
		}
		if (window->keys['S'] == 1) {
			transform.position.z -= dt;
		}
		if (window->keys['A'] == 1) {
			transform.position.x -= dt;
		}
		if (window->keys['D'] == 1) {
			transform.position.x += dt;
		}
		if (window->keys['Q'] == 1) {
			transform.rotation = Quaternion(Vector3(0, 1, 0), dt) * transform.rotation;
		}
		if (window->keys['E'] == 1) {
			transform.rotation = Quaternion(Vector3(0, 1, 0), -dt) * transform.rotation;
		}
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		mesh.Draw(core, camera, renderMatrix);
	}
};