#pragma once
#include "BaseCollisionShape.h"
#include "MyMath.h"
#include "BasePhysicalObject.h"

class ShapeSphere : public BaseCollisionShape {
public:
	float radius;

	ShapeSphere(BasePhysicalObject* owner, const float& r) 
		: BaseCollisionShape(owner), radius(r) {}
	
	bool CheckCollision(const BaseCollisionShape* other) const override {
		if (auto sphere = dynamic_cast<const ShapeSphere*>(other)) {
			Vector3 to = sphere->owner->transform.position - owner->transform.position;
			float length = to.Length();
			if (length <= (radius + sphere->radius)) {
				return true;
			}
		}

		return false;
	}

	bool TestCollision(const BaseCollisionShape* other, CollisionResult& res) const {
		if (auto sphere = dynamic_cast<const ShapeSphere*>(other)) {
			Vector3 to = sphere->owner->transform.position - owner->transform.position;
			float length = to.Length();
			float radiusSum = radius + sphere->radius;
			if (length > radiusSum) {
				return false;
			}

			if (length < 1e-4f) {
				res.normal = { 0,1,0 };
			}
			else {
				res.normal = to / length;
			}

			res.penetration = radiusSum - length;
			res.contactPoint = owner->transform.position 
				+ res.normal * (radius - res.penetration * 0.5f);
			return true;
		}

		return false;
	}
};