#pragma once

class BasePhysicalObject;

class BaseCollisionShape {
public:
	BasePhysicalObject* owner;

	BaseCollisionShape(BasePhysicalObject* owner) {
		this->owner = owner;
	}

	virtual bool CheckCollision(BaseCollisionShape* other) const = 0;
};