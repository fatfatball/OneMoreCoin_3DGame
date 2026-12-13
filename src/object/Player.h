#pragma once
#include "BasePhysicalObject.h"
#include "ShapeSphere.h"
#include "Core.h"
#include "Scene.h"
#include "Ground.h"
#include "PinballTrigger.h"

class Player : public BasePhysicalObject{
public:
	Core* core;
	float inputForceMagnitude;
	float mouseSensitivity;
	float walkSpeed;
	float eyeOffset; // offset the camera pos from the center
	float jumpVelocity; // cm/s

	float yaw;
	float pitch;
	const float maxPitch = PI / 2.f - 0.01f;
	Transform renderTransform;

	bool isOnGround;
	bool isFJustPressed;
	bool isFPrevPressed;

	Player(Core* core, Window* windowPtr, Scene* scenePtr) : BasePhysicalObject(windowPtr, scenePtr) {
		this->core = core;
		mass = 50.0f; // 50kg
		inputForceMagnitude = 50000.0f;
		velocityDamping = 0.9f;
		mouseSensitivity = 0.001f; // rad / pixel
		walkSpeed = 400; // 4m/s
		collisionShape = std::make_unique<ShapeSphere>(this, 90); // 180cm high
		eyeOffset = 75;
		jumpVelocity = 400.f;
		transform.position = { 0,90,0 };
		yaw = PI;
		pitch = 0.f;
		int a, b;
		window->GetMouseDelta(a, b);
	}

	void FixedUpdate(const float& dt) override {
		float forwardInput = 0;
		if (window->keys['W'] == 1) {
			forwardInput += 1;
		}
		if (window->keys['S'] == 1) {
			forwardInput -= 1;
		}
		float rightInput = 0;;
		if (window->keys['A'] == 1) {
			rightInput -= 1;
		}
		if (window->keys['D'] == 1) {
			rightInput += 1;
		}

		if (window->keys['F'] == 1) {
			if (!isFPrevPressed) {
				isFJustPressed = true;
			}
			else {
				isFJustPressed = false;
			}
			isFPrevPressed = true;
		}
		else {
			isFPrevPressed = false;
		}

		Vector3 forward = transform.rotation.Rotate(Vector3(0, 0, 1));
		Vector3 right = transform.rotation.Rotate(Vector3(1, 0, 0));
		forward.y = 0.f;
		right.y = 0.f;
		forward = forward.Normalize();
		right = right.Normalize();
		Vector3 direction = forward * forwardInput + right * rightInput;

		Vector3 targetVelocity = { 0,0,0 };
		if (direction.LengthSquare() > 1e-4f) {
			direction = direction.Normalize();
			targetVelocity = direction * walkSpeed;
		}

		Vector3 curVelocity = {physicState.velocity.x, 0, physicState.velocity.z};
		Vector3 desiredForce = (targetVelocity - curVelocity) / dt * mass;
		if (desiredForce.Length() > inputForceMagnitude) {
			desiredForce = desiredForce.Normalize() * inputForceMagnitude;
		}
		physicState.force += desiredForce;

		if (window->keys[VK_SPACE] == 1 && isOnGround) {
			prevPhysicState.velocity = Vector3(prevPhysicState.velocity.x, jumpVelocity, prevPhysicState.velocity.z);
		}

		Vector3 gravity = { 0, -GRAVITY_ACCELERATION, 0 };
		physicState.force += gravity * mass;
		isOnGround = false;
	}

	void Update(const float& dt) override {
		// update self rotation by mouse input
		int dx, dy;
		window->GetMouseDelta(dx, dy);
		yaw = MyMath::WarpAngle(yaw + dx * mouseSensitivity);
		pitch = pitch + dy * mouseSensitivity;
		pitch = std::clamp(pitch, -maxPitch, maxPitch);

		Quaternion qYaw = { Vector3(0,1,0), yaw };
		Quaternion qPitch = { Vector3(1,0,0), pitch };
		transform.rotation = qYaw.Normalize();

		Quaternion cameraRotation = (qYaw * qPitch).Normalize();
		
		// update camera pos and look at
		Vector3 look = cameraRotation.Rotate(Vector3(0, 0, 1));
		Vector3 pos = renderTransform.position;
		pos.y = pos.y + eyeOffset;
		scene->camera.globalPosition = pos;
		scene->camera.target = scene->camera.globalPosition + look;
	}

	Matrix GetRenderMatrix(const float& alpha) override {
		renderTransform = Transform::Interpolate(prevTransform, transform, alpha);
		return renderTransform.ToMatrix();
	}

	void OnCollision(BasePhysicalObject* other, const Vector3& normal,
		const Vector3& position, const float& penetration) override {
		if (!other->isTrigger && normal.y < 0) {
			isOnGround = true;
		}

		if (auto trigger = dynamic_cast<PinballTrigger*>(other)) {
			if (isFJustPressed) {
				trigger->TriggerLaunch();
			}
		}
	}
};