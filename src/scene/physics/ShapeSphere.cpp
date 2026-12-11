#include "ShapeSphere.h"
#include "ShapePlane.h"

bool ShapeSphere::CheckCollision(const BaseCollisionShape* other) const {
	CollisionResult res;
	return TestCollision(other, res);
}

bool ShapeSphere::TestCollision(const BaseCollisionShape* other, CollisionResult& res) const {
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

	if (auto plane = dynamic_cast<const ShapePlane*>(other)) {
		CollisionResult planeRes;
		if (!plane->TestCollision(this, planeRes)) {
			return false;
		}

		res.normal = planeRes.normal * -1;
		res.contactPoint = planeRes.contactPoint;
		res.penetration = planeRes.penetration;
		return true;
	}

	return false;
}
