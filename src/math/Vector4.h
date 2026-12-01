#pragma once
#include <iostream>
#include "Vector3.h"
#include "Point3D.h"

class Vector4 {
public:
	union {
		float v[4];
		struct { float x, y, z, w; };
	};

	Vector4() {
		x = 0.f;
		y = 0.f;
		z = 0.f;
		w = 0.f;
	}

	Vector4(const float& xx, const float& yy, const float& zz, const float& ww) {
		x = xx;
		y = yy;
		z = zz;
		w = ww;
	}

	Vector4(const Vector3& vec3) {
		x = vec3.x;
		y = vec3.y;
		z = vec3.z;
		this->w = 0;
	}

	Vector4(const Vector3& vec3, const float& w) {
		x = vec3.x;
		y = vec3.y;
		z = vec3.z;
		this->w = w;
	}

	Vector4(const Point3D& p) {
		x = p.x;
		y = p.y;
		z = p.z;
		this->w = 1;
	}

	Vector4 operator*(const float& val) const {
		return {
			x * val,
			y * val,
			z * val,
			w * val
		};
	}

	Vector4 operator/(const float& val) const {
		return {
			x / val,
			y / val,
			z / val,
			w / val
		};
	}

	Vector4 operator+(const Vector4& other) const {
		return {
			x + other.x,
			y + other.y,
			z + other.z,
			w + other.w
		};
	}

	Vector4 operator-(const Vector4& other) const {
		return {
			x - other.x,
			y - other.y,
			z - other.z,
			w - other.w
		};
	}

	friend std::ostream& operator<<(std::ostream& os, const Vector4& vec) {
		os << '{' << '\t' << vec.x << ",\n\t"
			<< vec.y << ",\n\t"
			<< vec.z << ",\n\t"
			<< vec.w << "\t}\n";
		return os;
	}

	Vector3 GetVector3() const {
		float w_inv = 1.f / w;
		return Vector3{
			x * w_inv,
			y * w_inv,
			z * w_inv
		};
	}

	Vector4 DivideW() const {
		float invW = 1.f / w;
		return {
			x * invW,
			y * invW,
			z * invW,
			invW
		};
	}

	Vector4 MapToScreen(const int& width, const int&height) const {
		// turn a projected, divided by w point onto the screen
		return {
			(x + 1.f) * 0.5f * width,
			(1.f - (y + 1.f) * 0.5f)* height,
			z,
			w
		};
	}
};