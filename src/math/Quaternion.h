#pragma once
#include "Vector3.h"
#include "Matrix.h"
#include <cmath>
#include <iostream>
#include <algorithm>

class Quaternion {
public:
	union {
		struct { float a, b, c, d; };
		float q[4];
	};

	Quaternion() : a(0), b(0), c(0), d(1) {}

	Quaternion(const float& a, const float& b, const float& c, const float& d)
		: a(a), b(b), c(c), d(d) {}

	Quaternion(const Vector3& v, const float& theta) {
		// the input v should be normalized
		d = std::cos(theta / 2.f);
		float s = std::sin(theta / 2.f);
		a = v.x * s;
		b = v.y * s;
		c = v.z * s;
	}

	float& operator[](int index) {
		return q[index];
	}

	Quaternion operator/(const float& val) const {
		return { a / val, b / val, c / val, d / val };
	}

	Quaternion operator*(const float& val) const {
		return { a * val, b * val, c * val, d * val };
	}

	Quaternion operator-(const Quaternion& o) const {
		return { a - o.a, b - o.b, c - o.c, d - o.d };
	}

	Quaternion operator+(const Quaternion& o) const {
		return { a + o.a, b + o.b, c + o.c, d + o.d };
	}

	Quaternion operator*(const Quaternion& o) const {
		// delta * current: rotate in world space
		// current * delta: rotate in local space
		return {
			d * o.a + a * o.d + b * o.c - c * o.b,
			d * o.b - a * o.c + b * o.d + c * o.a,
			d * o.c + a * o.b - b * o.a + c * o.d,
			d * o.d - a * o.a - b * o.b - c * o.c
		};
	}

	friend std::ostream& operator<<(std::ostream& os, const Quaternion& q) {
		os << "{\t" << q.d << "\t+ " << q.a << "i\t+ " << q.b << "j\t+ " << q.c << "k\t}\n";
		return os;
	}

	float DotProduct(const Quaternion& o) const {
		return d * o.d + a * o.a + b * o.b + c * o.c;
	}

	float Magnitude() const {
		return std::sqrtf(a * a + b * b + c * c + d * d);
	}

	Quaternion Normalize() const {
		float m = Magnitude();
		return { a / m,b / m,c / m,d / m };
	}

	Quaternion Conjugate() const {
		return { -a, -b, -c, d };
	}

	Quaternion Inverse() const {
		return Conjugate() / (a * a + b * b + c * c + d * d);
	}

	static Quaternion Slerp(const Quaternion& q1, const Quaternion& q2, const float& alpha) {
		// cannot handle when two rotations are exactly backwards to each other
		float dot = std::clamp(q1.DotProduct(q2), -1.f, 1.f);
		float theta = std::acosf(std::fabs(dot));
		float s = std::sin(theta);
		if (s < 1e-4f) {
			return q1;
		}

		if (dot > 0) {
			return q1 * std::sin(theta * (1 - alpha)) / s + q2 * std::sin(theta * alpha) / s;
		}
		else {
			return q1 * std::sin(theta * (1 - alpha)) / s - q2 * std::sin(theta * alpha) / s;
		}
	}

	Vector3 Rotate(const Vector3& vec) const {
		Quaternion p = { vec.x, vec.y, vec.z, 0 };
		p = *this * p * Conjugate();
		return { p.a,p.b,p.c };
	}

	Matrix ToMatrix() const {
		// this quaternion needs to be normalized
		float aa = a * a, ab = a * b, ac = a * c;
		float bb = b * b, bc = b * c, cc = c * c;
		float da = d * a, db = d * b, dc = d * c;
		return {
			1 - 2 * (bb + cc),	2 * (ab - dc),		2 * (ac + db),		0,
			2 * (ab + dc),		1 - 2 * (aa + cc),	2 * (bc - da),		0,
			2 * (ac - db),		2 * (bc + da),		1 - 2 * (aa + bb),	0,
			0,					0,					0,					1
		};
	}
};