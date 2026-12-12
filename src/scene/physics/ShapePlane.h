#pragma once
#include "BaseCollisionShape.h"
#include "MyMath.h"
#include "BasePhysicalObject.h"

// default 2x2 facing up plane, centered at local (0,0,0)
class ShapePlane : public BaseCollisionShape {
public:
	//Quaternion rotation;
	//Vector3 scale; // y is useless, only x and z

	ShapePlane(BasePhysicalObject* owner) 
		: BaseCollisionShape(owner) {
		//scale = { 1,1,1 };
		//rotation = { 0,0,0,1 };
	}

	Vector3 GetWorldNormal() const {
		return owner->transform.rotation.Rotate(Vector3(0, 1, 0)).Normalize();
	}

	bool CheckCollision(const BaseCollisionShape* other) const override;
	bool TestCollision(const BaseCollisionShape* other, CollisionResult& res) const override;
};