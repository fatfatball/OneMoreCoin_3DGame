#pragma once
#include "BaseCollisionShape.h"
#include "MyMath.h"
#include "BasePhysicalObject.h"

class ShapeSphere : public BaseCollisionShape {
public:
	float radius;

	ShapeSphere(BasePhysicalObject* owner, const float& r) 
		: BaseCollisionShape(owner), radius(r) {}
	
	bool CheckCollision(const BaseCollisionShape* other) const override;
	bool TestCollision(const BaseCollisionShape* other, CollisionResult& res) const override;
};