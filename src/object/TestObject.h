#pragma once
#include "BaseObject.h"
#include "Window.h"
#include "Core.h"
#include "Scene.h"
#include "MyMath.h"
#include "AnimatedMesh.h"

class TestObject : public BaseObject {
public:
	AnimatedMesh mesh;
	Core* core;

	TestObject(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager,
		TextureManager* textures)
		: BaseObject(windowPtr, scenePtr) {
		this->core = core;
		mesh.Create(core, "./Models/TRex.gem", shaderManager, psoManager, textures, "TRexTest");
		transform.scale = { 0.01f, 0.01f, 0.01f };
	}

	~TestObject() {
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

	void Update(const float& dt) override {
		mesh.Update(dt, "Run");
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		mesh.Draw(core, camera, renderMatrix);
	}
};