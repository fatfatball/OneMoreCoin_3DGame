#pragma once
#include "BasePhysicalObject.h"
#include <vector>

class PhysicsWorld {
public:
	std::vector<BasePhysicalObject*> physicalObjects; // record, not owned.

	void AddPhysicalObject(BasePhysicalObject* obj) {
		physicalObjects.push_back(obj);
	}

	void RemovePhysicalObject(BasePhysicalObject* obj) {
		// find and remove the object from the list
		auto it = std::find(physicalObjects.begin(), physicalObjects.end(), obj);
		if (it != physicalObjects.end()) {
			physicalObjects.erase(it);
		}
	}

	void FixedUpdate(const float& dt) {
		for (auto& obj : physicalObjects) {
			if (!obj->isActive || obj->isPendingDestroy) {
				continue;
			}
			obj->UpdatePhysicalPosition(dt);
		}

		// solve constraints
		// collision
		int size = physicalObjects.size();
		BasePhysicalObject* a, * b;
		for (int i = 0; i < size; ++i) {
			a = physicalObjects[i];
			if (!a->isActive || a->isPendingDestroy || !a->collisionShape) {
				continue;
			}
			for (int j = i + 1; j < size; ++j) {
				b = physicalObjects[j];
				if (!b->isActive || b->isPendingDestroy || !b->collisionShape) {
					continue;
				}
				// test the collision 
				CollisionResult res;
				if (!a->collisionShape->TestCollision(b->collisionShape.get(), res)) {
					continue;
				}
				if (res.penetration < 1e-4f) {
					continue;
				}

				// constraint projection
				if (!a->isTrigger && !b->isTrigger) {
					float wA = a->GetInverseMass();
					float wB = b->GetInverseMass();
					float wSum = wA + wB;
					if (wSum > 1e-4f) {
						//Vector3 correction = res.normal * (res.penetration * stiffness / wSum);
						Vector3 correction = res.normal * (res.penetration / wSum);
						a->transform.position -= correction * wA;
						b->transform.position += correction * wB;
					}
				}

				a->OnCollision(b, res.normal, res.contactPoint);
				b->OnCollision(a, res.normal * -1, res.contactPoint);
			}
		}
		
		for (auto& obj : physicalObjects) {
			if (!obj->isActive || obj->isPendingDestroy) {
				continue;
			}
			obj->UpdateVelocity(dt);
		}
	}
};