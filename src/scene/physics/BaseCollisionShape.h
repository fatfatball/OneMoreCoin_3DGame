#pragma once

class ColissionShape {
public:
	virtual ~ColissionShape() = default;
	virtual bool CheckCollision(const ColissionShape* other) const = 0;
};