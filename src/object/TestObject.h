#pragma once
#include "BaseObject.h"
#include "Window.h"
#include "Core.h"
#include "Scene.h"
#include "MyMath.h"
#include "AnimatedMesh.h"
#include "Cylinder.h"
#include "MeshAttachment.h"

class TestObject : public BaseObject {
public:
	AnimatedMesh mesh;
	MeshAttachment attachment;
	Core* core;

	TestObject(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager,
		TextureManager* textures)
		: BaseObject(windowPtr, scenePtr) {
		this->core = core;
		mesh.Create(core, "./Models/TRex.gem", shaderManager, psoManager, textures, "TRexTest");
		auto cylinder = std::make_unique<Cylinder>();
		cylinder->Create(core, shaderManager, psoManager, "cylinder");
		attachment.attachmentOffset.scale = { 0.5f, 0.5f, 0.5f };
		attachment.attachmentOffset.position = { 0,2,0 };
		attachment.Create(std::move(cylinder));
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
		Matrix attachmentMatrix = attachment.GetAttachmentMatrix(renderMatrix, mesh.GetBoneAttachmentMatrix("Jaw"));
		attachment.Draw(core, camera, attachmentMatrix);
	}
};