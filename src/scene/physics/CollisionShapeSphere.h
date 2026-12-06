#pragma once
#include "BaseCollisionShape.h"
#include "MyMath.h"
#include "BasePhysicalObject.h"

class CollisionShapeSphere : public BaseCollisionShape {
public:
	float radius;

	CollisionShapeSphere(BasePhysicalObject* owner, const float& r) : BaseCollisionShape(owner){
		radius = r;
	}
	
	bool CheckCollision(BaseCollisionShape* other) const override {
		if (auto sphere = dynamic_cast<CollisionShapeSphere*>(other)) {
			Vector3 to = sphere->owner->transform.position - owner->transform.position;
			float length = to.Length();
			if (length <= (radius + sphere->radius)) {
				return true;
			}
		}

		return false;
	}
};