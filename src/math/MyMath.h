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

struct Transform {
	Vector3 position;
	Quaternion rotation; // rotation should always be normalized
	Vector3 scale;
	Transform() : position(0, 0, 0), rotation(0, 0, 0, 1), scale(1, 1, 1) {}

	Matrix ToMatrix() const {
		Matrix translationMatrix = Matrix::GetTranslationMatrix(position.x, position.y, position.z);
		Matrix rotationMatrix = rotation.ToMatrix();
		Matrix scaleMatrix = Matrix::GetScalingMatrix(scale.x, scale.y, scale.z);
		return translationMatrix * rotationMatrix * scaleMatrix;
	}

	static Transform Interpolate(const Transform& a, const Transform& b, float t) {
		Transform result;
		result.position = a.position * (1 - t) + b.position * t;
		result.rotation = Quaternion::Slerp(a.rotation, b.rotation, t).Normalize();
		result.scale = a.scale * (1 - t) + b.scale * t;
		return result;
	}
};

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