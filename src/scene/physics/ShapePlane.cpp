#include "ShapePlane.h"
#include "ShapeSphere.h"

bool ShapePlane::CheckCollision(const BaseCollisionShape* other) const {
	CollisionResult res;
	return TestCollision(other, res);
}

bool ShapePlane::TestCollision(const BaseCollisionShape* other, CollisionResult& res) const {
	auto* sphere = dynamic_cast<const ShapeSphere*>(other);
	if (!sphere) {
		return false;
	}

	Vector3 planeCenter = owner->transform.position;
	Vector3 sphereCenter = sphere->owner->transform.position;
	Vector3 localSphere = owner->transform.rotation.Conjugate().Rotate(sphereCenter - planeCenter);

	float halfX = owner->transform.scale.x;
	float halfZ = owner->transform.scale.z;
	Vector3 closestLocal = {
		std::clamp(localSphere.x, -halfX, halfX),
		0,
		std::clamp(localSphere.z, -halfZ, halfZ)
	};
	Vector3 delta = localSphere - closestLocal;
	float dist = delta.Length();
	if (dist > sphere->radius) {
		return false;
	}
	
	Vector3 normalLocal = { 0,1,0 };
	if (dist > 1e-4f) {
		normalLocal = delta / dist;
	}
	Vector3 normalWorld = owner->transform.rotation.Rotate(normalLocal).Normalize();
	Vector3 contactWorld = planeCenter + owner->transform.rotation.Rotate(closestLocal);

	res.normal = normalWorld;
	res.penetration = sphere->radius - dist;
	res.contactPoint = contactWorld;

	return true;
}
