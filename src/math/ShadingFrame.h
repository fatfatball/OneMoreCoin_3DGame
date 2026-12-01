#pragma once
#include "Vector3.h"
#include "Matrix.h"
#include <iostream>
#include <cassert>
#include <cmath>

class ShadingFrame {
public:
	Vector3 t, b, n;

	ShadingFrame(const Vector3& n) {
		// the input should be normalized
		Vector3 u_p;
		if (std::fabs(n.x) > 1.f - 1e-4f) {
			u_p = { 0,1,0 };
		}
		else {
			u_p = { 1,0,0 };
		}

		Vector3 u = (u_p - n * n.DotProduct(u_p)).Normalize();
		Vector3 v = n.CrossProduct(u);
		this->t = u;
		this->b = v;
		this->n = n;
	}

	ShadingFrame(const Vector3& n, const Vector3& t) {
		// the input should be normalized
		Vector3 b = n.CrossProduct(t);
		this->t = t;
		this->b = b;
		this->n = n;
	}

	friend std::ostream& operator<<(std::ostream& os, const ShadingFrame& frame) {
		os << '{' << '\t' << frame.t.x << '\t' << frame.b.x << '\t' << frame.n.x << std::endl;
		os << '\t' << frame.t.y << '\t' << frame.b.y << '\t' << frame.n.y << std::endl;
		os << '\t' << frame.t.z << '\t' << frame.b.z << '\t' << frame.n.z << '\t' << '}' << std::endl;
		return os;
	}

	Vector3& operator[](int index) {
		assert(index >=0 && index <=2);
		if (index == 0) {
			return t;
		}
		else if (index == 1) {
			return b;
		}
		else {
			return n;
		}
	}

	Vector3 ForwardTransform(const Vector3& vec) const {
		return t * vec.x + b * vec.y + n * vec.z;
	}

	Vector3 InverseTransform(const Vector3& vec) const {
		return Vector3{
			t.DotProduct(vec),
			b.DotProduct(vec),
			n.DotProduct(vec)
		};
	}

	Matrix ToMatrix() const {
		return Matrix{
			t.x, b.x, n.x, 0,
			t.y, b.y, n.y, 0,
			t.z, b.z, n.z, 0,
			0,0,0,1
		};
	}
};