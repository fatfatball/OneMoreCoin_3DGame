#pragma once
#define _USE_MATH_DEFINES
#include <cmath>
#include "Vector3.h"
#include "Vector4.h"
#include "Matrix.h"
#include "ShadingFrame.h"
#include "VectorSpherical.h"
#include "Quaternion.h"
#include "Color.h"
#include "BezierCurve.h"
#include <algorithm>

#define PI 3.141592653589793238

class MyMath {
public:
	template<typename T>
	static T Lerp(const T a, const T b, float t) {
		return a * (1.0f - t) + b * t;
	}

	static Color SimpleShading(const Vector3& interpNormal) {
		Vector3 omega_i = Vector3(1, 1, 1).Normalize();
		Vector3 N = interpNormal.Normalize();
		Color rho(0, 1.0f, 0);
		Color L(1.0f, 1.0f, 1.0f);
		return (rho / PI) * L * std::fmax(omega_i.DotProduct(N), 0.f);
	}

	static float WarpAngle(const float& angle) {
		return std::remainder<float>(angle, 2 * PI);
	}
};