#pragma once
#include "AnimatedMesh.h"
#include "BasePhysicalObject.h"
#include "PinballLauncher.h"
#include "Window.h"
#include "Core.h"
#include "Scene.h"
#include "MyMath.h"
#include "Cylinder.h"
#include "MeshAttachment.h"
#include "AnimationController.h"
#include "BaseAnimationState.h"
#include "Player.h"
#include "ShapeSphere.h"

class PinballTrigger : public BasePhysicalObject {
public:
	AnimatedMesh mesh;
	Core* core;
	MeshAttachment attachment;
	AnimationController animController;
	bool isEntered;
	PinballLauncher* launcher;

	PinballTrigger(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager,
		TextureManager* textures);

	~PinballTrigger() {
		mesh.CleanUp();
	}

	void FixedUpdate(const float& dt) override {
		animController.SetBool("isMoving", isEntered);
		isEntered = false;
	}

	void Update(const float& dt) override {
		animController.Update(dt);
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		mesh.Draw(core, camera, renderMatrix);
		Matrix attachmentMatrix = attachment.GetAttachmentMatrix(renderMatrix, mesh.GetBoneAttachmentMatrix("Jaw"));
		attachment.Draw(core, camera, attachmentMatrix);
	}

	void OnCollision(BasePhysicalObject* other, const Vector3& normal,
		const Vector3& position, const float& penetration) override {
		if (auto player = dynamic_cast<Player*>(other)) {
			isEntered = true;
		}
	}

	void TriggerLaunch() {
		launcher->TriggerLaunch();
	}
};

class RunState : public BaseAnimationState {
public:
	PinballTrigger* trigger;
	RunState(AnimationController* c, PinballTrigger* trigger) : BaseAnimationState(c) {
		this->trigger = trigger;
		stateName = "Run";
		animationName = "Run";
		isLoop = true;
		speed = 1.0f;

		AddTransition("Idle", [](const AnimationController* c) {
			return !c->GetBool("isMoving");
			}, 0);
	}

	void OnEnter() override {
		trigger->TriggerLaunch();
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
