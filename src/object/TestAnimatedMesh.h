#pragma once
#include "BaseObject.h"
#include "Window.h"
#include "Core.h"
#include "Scene.h"
#include "MyMath.h"
#include "AnimatedMesh.h"
#include "Cylinder.h"
#include "MeshAttachment.h"
#include "AnimationController.h"
#include "BaseAnimationState.h"

class RunState : public BaseAnimationState {
public:
	RunState(AnimationController* c) : BaseAnimationState(c) {
		stateName = "Run";
		animationName = "Run";
		isLoop = true;
		speed = 1.0f;

		AddTransition("Idle", [](const AnimationController* c) {
			return !c->GetBool("isMoving");
			}, 0);
	}
};

class IdleState : public BaseAnimationState {
public:
	IdleState(AnimationController* c) : BaseAnimationState(c) {
		stateName = "Idle";
		animationName = "Idle";
		isLoop = true;
		speed = 1.0f;

		AddTransition("Run", [](const AnimationController* c) {
			return c->GetBool("isMoving");
			}, 0);
	}
};

class TestAnimatedMesh : public BaseObject {
public:
	AnimatedMesh mesh;
	Core* core;
	MeshAttachment attachment;
	AnimationController animController;

	TestAnimatedMesh(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager,
		TextureManager* textures)
		: BaseObject(windowPtr, scenePtr) {
		this->core = core;
		mesh.Create(core, "./Models/TRex.gem", shaderManager, psoManager, textures, "Test");
		animController.Create(&mesh);
		animController.AddState(std::make_unique<RunState>(&animController));
		animController.AddState(std::make_unique<IdleState>(&animController));
		animController.SetInitialState("Idle");
		animController.SetBool("isMoving", false);

		auto cylinder = std::make_unique<Cylinder>();
		cylinder->Create(core, shaderManager, psoManager, "cylinder");
		attachment.attachmentOffset.scale = { 0.5f, 0.5f, 0.5f };
		attachment.attachmentOffset.position = { 0,2,0 };
		attachment.Create(std::move(cylinder));
		transform.scale = { 0.01f, 0.01f, 0.01f };
	}

	~TestAnimatedMesh() {
		mesh.CleanUp();
	}

	void FixedUpdate(const float& dt) override {
		bool isMoving = false;
		if (window->keys['W'] == 1) {
			transform.position.z += dt;
			isMoving = true;
		}
		if (window->keys['S'] == 1) {
			transform.position.z -= dt;
			isMoving = true;
		}
		if (window->keys['A'] == 1) {
			transform.position.x -= dt;
			isMoving = true;
		}
		if (window->keys['D'] == 1) {
			transform.position.x += dt;
			isMoving = true;
		}
		if (window->keys['Q'] == 1) {
			transform.rotation = Quaternion(Vector3(0, 1, 0), dt) * transform.rotation;
		}
		if (window->keys['E'] == 1) {
			transform.rotation = Quaternion(Vector3(0, 1, 0), -dt) * transform.rotation;
		}
		animController.SetBool("isMoving", isMoving);
		animController.FixedUpdate(dt);
	}

	void Update(const float& dt) override {
		animController.Update(dt);
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		mesh.Draw(core, camera, renderMatrix);
		Matrix attachmentMatrix = attachment.GetAttachmentMatrix(renderMatrix, mesh.GetBoneAttachmentMatrix("Jaw"));
		attachment.Draw(core, camera, attachmentMatrix);
	}
};