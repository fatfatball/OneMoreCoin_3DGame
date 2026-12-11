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
		globalPosition = Vector3(0, 165, 1);
		target = Vector3(0, 0, 0);
		up = Vector3(0, 1, 0);
		fov = 104.5f * PI / 180.f;
		aspectRatio = 16.f / 9.f;
		nearPlane = 1.f;
		farPlane = 10000.f; // 100m
	}

	Matrix GetViewMatrix() const {
		return Matrix::GetViewMatrix(globalPosition, target, up);
	}
};