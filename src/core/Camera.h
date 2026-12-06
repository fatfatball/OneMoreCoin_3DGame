#pragma once
#include "MyMath.h"

class Camera {
public:
	Vector3 globalPosition;
	Vector3 target;
	Vector3 up;
	float fov;
	float aspectRatio;
	float nearPlane;
	float farPlane;

	Camera() {
		globalPosition = Vector3(0, 2, -7);
		target = Vector3(0, 0, 0);
		up = Vector3(0, 1, 0);
		fov = 104.5f * PI / 180.f;
		aspectRatio = 16.f / 9.f;
		nearPlane = 0.1f;
		farPlane = 100.f;
	}

	Matrix GetViewMatrix() const {
		return Matrix::GetViewMatrix(globalPosition, target, up);
	}
};