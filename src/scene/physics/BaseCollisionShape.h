#pragma once
#include "MyMath.h"

class BasePhysicalObject;

struct CollisionResult {
	Vector3 normal; // always pointing outside
	float penetration = 0;
	Vector3 contactPoint;
};

class BaseCollisionShape {
public:
	BasePhysicalObject* owner;

	BaseCollisionShape(BasePhysicalObject* owner) {
		this->owner = owner;
	}

	virtual ~BaseCollisionShape() = default;
	virtual bool CheckCollision(const BaseCollisionShape* other) const = 0;
	/// <summary>
	/// test for the collision between two shapes, and get the collision info.
	/// </summary>
	/// <param name="other">the other shape</param>
	/// <param name="res">to store the collision info</param>
	/// <returns>if it collides</returns>
	virtual bool TestCollision(const BaseCollisionShape* other, CollisionResult& res) const = 0;
};