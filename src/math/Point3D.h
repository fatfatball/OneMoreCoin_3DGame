#pragma once
#include "Vector3.h"
#include "Vector4.h"

class Point3D {
public:
	union {
		float v[3];
		struct { float x, y, z; };
	};

	Point3D() : x(0), y(0), z(0) {}

	explicit Point3D(const Vector3& vec) : x(vec.x), y(vec.y), z(vec.z) {}

	Point3D(const float& xx, const float& yy, const float& zz)
		: x(xx), y(yy), z(zz) {}

	Vector3 operator-(const Point3D& other) const {
		return Vector3{ x-other.x, y-other.y, z-other.z };
	}

	Point3D operator+(const Vector3& vec) const {
		return { x + vec.x, y + vec.y, z + vec.z };
	}

	Point3D& operator+=(const Vector3& vec) {
		x += vec.x;
		y += vec.y;
		z += vec.z;
		return *this;
	}

	Point3D operator-(const Vector3& vec) const {
		return { x - vec.x, y - vec.y, z - vec.z };
	}

	Point3D& operator-=(const Vector3& vec) {
		x -= vec.x;
		y -= vec.y;
		z -= vec.z;
		return *this;
	}

	Vector3 ToVector3() const {
		return Vector3{ x,y,z };
	}
};