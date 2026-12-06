#pragma once
#include "BaseObject.h"
#include <algorithm>
#include "MyMath.h"
#include "BaseCollisionShape.h"
#include <memory>

struct PhysicalState {
	Vector3 velocity;
	Vector3 force;
};

class BasePhysicalObject : public BaseObject {
public:
	PhysicalState physicState;
	PhysicalState prevPhysicState;
	float mass;
	float maxSpeed;
	float maxForce;
	float velocityDamping; // damping factor for velocity, percent per second
	bool isFixed; // if true, the object will not be moved by inner constraints, but can still be moved by others.
	bool isStatic; // if true, the object will not move, but can still collide with other objects
	
	// it needs a collision shape
	// the collision shape can detect collision with other objects, and can be used to resolve collision.
	std::unique_ptr<BaseCollisionShape> collisionShape;

	BasePhysicalObject(Window* windowPtr, Scene* scenePtr) : BaseObject(windowPtr, scenePtr) {
		mass = 1.0f;
		maxSpeed = 1e10f;
		maxForce = 1e10f;
		velocityDamping = 1.f;
		isFixed = false;
		isStatic = false;
	}

	//virtual void OnCollision(BasePhysicalObject* other) {} // this is only for test.
	virtual void OnCollision(BasePhysicalObject* other, const Vector3& normal, const Vector3& position) {}

	void UpdatePrevStates() override {
		BaseObject::UpdatePrevStates();
		prevPhysicState = physicState;
		physicState.force = {};
	}

	/// <summary>
	/// update the physical effects of this frame. 
	/// automatically called by the scene, no need to call it manually.
	/// </summary>
	/// <param name="dt">delta time</param>
	void UpdatePhysicalPosition(const float& dt) {
		if (physicState.force.Length() > maxForce) {
			physicState.force = physicState.force.Normalize() * maxForce;
		}
		// update position using Verlet Integration
		// calculate damping
		float damping = std::powf(velocityDamping, dt);
		// v(t+dt) = v(t) * damping + F/m * dt
		physicState.velocity = prevPhysicState.velocity * damping + physicState.force / mass * dt;
		// clamp velocity to maxVelocity
		if (physicState.velocity.Length() > maxSpeed) {
			physicState.velocity = physicState.velocity.Normalize() * maxSpeed;
		}

		// p(t+dt) = x(t) + v(t+dt)dt
		transform.position = prevTransform.position + physicState.velocity * dt;
	}

	/// <summary>
	/// update the overall velocity during this frame in the end of the frame. 
	/// automatically called by the scene, no need to call it manually.
	/// </summary>
	/// <param name="dt">delta time</param>
	void UpdateVelocity(const float& dt) {
		// v(t+dt) = [p'(t+dt) - x(t)] / dt 
		physicState.velocity = (transform.position - prevTransform.position) / dt;
	}
};