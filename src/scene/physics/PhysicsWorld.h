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

		// test for the sphere collider.
		int size = physicalObjects.size();
		for (int i = 0; i < size; ++i) {
			if (!physicalObjects[i]->isActive || physicalObjects[i]->isPendingDestroy) {
				continue;
			}
			for (int j = i + 1; j < size; ++j) {
				if (!physicalObjects[j]->isActive || physicalObjects[j]->isPendingDestroy) {
					continue;
				}
				// test collision check
				if (physicalObjects[i]->collisionShape->CheckCollision(physicalObjects[j]->collisionShape.get())) {
					physicalObjects[i]->OnCollision(physicalObjects[j], {}, {});
					physicalObjects[j]->OnCollision(physicalObjects[i], {}, {});
				}
			}
		}

		// constraints solving, including collision and other.
		// TODO
		
		for (auto& obj : physicalObjects) {
			if (!obj->isActive || obj->isPendingDestroy) {
				continue;
			}
			obj->UpdateVelocity(dt);
		}
	}
};