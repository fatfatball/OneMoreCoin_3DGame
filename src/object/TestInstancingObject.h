#pragma once
#include "BaseObject.h"
#include "Window.h"
#include "Core.h"
#include "Scene.h"
#include "MyMath.h"
#include "StaticMesh.h"
#include "InstancingStaticMesh.h"
#include <random>

class TestInstancingObject : public BaseObject {
public:
	InstancingStaticMesh mesh;
	Core* core;

	TestInstancingObject(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager,
		TextureManager* textures)
		: BaseObject(windowPtr, scenePtr) {
		this->core = core;
		mesh.Create(core, "./Models/banana1.gem", shaderManager, psoManager, textures, "testInstancing",
			"./shaders/InstancingStaticVs.txt", "./shaders/AlphaTestPS.txt", 256);
		std::vector<INSTANCE> instances;
		std::mt19937 engine(std::random_device{}());
		std::uniform_real_distribution<float> dist(0, 2 * PI);

		int interval = 200;
		for (int i = 500; i < 2000; i += interval) {
			for (int j = -2000+interval; j < 2000; j += interval) {
				instances.push_back({ Matrix::GetTranslationMatrix(j,0,-i) * Matrix::GetRotationY(dist(engine))});
				//instances.push_back({ Matrix::GetTranslationMatrix(j,0,-i)});
			}
		}
		mesh.SetInstances(core, instances);
	}

	~TestInstancingObject() {
		mesh.CleanUp();
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		mesh.Draw(core, camera, renderMatrix);
	}
};