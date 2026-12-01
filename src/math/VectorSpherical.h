#pragma once
#include "Vector3.h"
#include <cmath>
#include <algorithm>

// default: z up
// theta: angle to z; phi: angle from x to y
class VectorSpherical {
public:
	union {
		float v[3];
		struct { float theta, phi, r; };
	};

	float& operator[](int index) {
		return v[index];
	}

	VectorSpherical() : theta(0), phi(0), r(0) {}

	VectorSpherical(const float& t, const float& p, const float& l) : theta(t), phi(p), r(l) {}

	VectorSpherical(const Vector3& vec) {
		r = vec.Length();
		theta = std::acosf(std::clamp(vec.z / r, -1.f, 1.f));
		phi = std::atan2f(vec.y, vec.x);
	}

	Vector3 ToVector3() const {
		float s = std::sin(theta);
		return {
			r * s * std::cos(phi),
			r * s * std::sin(phi),
			r * std::cos(theta)
		};
	}

	static VectorSpherical FromUnitVector(const Vector3& vec) {
		return {
			std::acosf(vec.z), std::atan2f(vec.y, vec.x), 1.f
		};
	}
};