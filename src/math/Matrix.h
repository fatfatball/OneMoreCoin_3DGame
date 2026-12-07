#pragma once
#include "Vector4.h"
#include "Vector3.h"
#include "Point3D.h"
#include <cmath>
#include <iostream>

class Matrix {
public:
	union {
		float a[4][4];
		float m[16];
	};

	Matrix() {
		for (int i = 0; i < 16; ++i) {
			m[i] = 0.f;
		}
	}

	Matrix(const int& i) {
		if (i == 1) { // identity
			for (int i = 0; i < 16; ++i) {
				if (i == 0 || i == 5 || i == 10 || i == 15) {
					m[i] = 1.f;
				}
				else {
					m[i] = 0.f;
				}
			}
		}
		else { // zero
			for (int i = 0; i < 16; ++i) {
				m[i] = 0.f;
			}
		}
	}

	Matrix(const float& a0, const float& a1, const float& a2, const float& a3,
		const float& a4, const float& a5, const float& a6, const float& a7,
		const float& a8, const float& a9, const float& a10, const float& a11,
		const float& a12, const float& a13, const float& a14, const float& a15) {
		m[0] = a0;
		m[1] = a1;
		m[2] = a2;
		m[3] = a3;
		m[4] = a4;
		m[5] = a5;
		m[6] = a6;
		m[7] = a7;
		m[8] = a8;
		m[9] = a9;
		m[10] = a10;
		m[11] = a11;
		m[12] = a12;
		m[13] = a13;
		m[14] = a14;
		m[15] = a15;
	}

	float& operator[](int index) {
		return m[index];
	}

	Matrix operator*(const Matrix& other) const {
		return this->Multiply(other);
	}

	friend std::ostream& operator<<(std::ostream& os, const Matrix& m) {
		os << '{' << '\t';
		for (int i = 0; i < 4; ++i) {
			for (int j = 0; j < 4; ++j) {
				os << m.a[i][j] << '\t';
			}
			if (i != 3) {
				os << std::endl << '\t';
			}
		}
		os << '}' << std::endl;
		return os;
	}

	static Matrix GetIdentity() {
		return Matrix(1);
	}

	Vector4 Multiply(const Vector4& v) const {
		// this * other
		return Vector4{
			v.x * m[0] + v.y * m[1] + v.z * m[2] + v.w * m[3],
			v.x * m[4] + v.y * m[5] + v.z * m[6] + v.w * m[7],
			v.x * m[8] + v.y * m[9] + v.z * m[10] + v.w * m[11],
			v.x * m[12] + v.y * m[13] + v.z * m[14] + v.w * m[15]
		};
	}

	Matrix Multiply(const Matrix& matrix) const {
		// this * other
		Matrix ret;
		ret.m[0] = m[0] * matrix.m[0] + m[1] * matrix.m[4] + m[2] * matrix.m[8] + m[3] * matrix.m[12];
		ret.m[1] = m[0] * matrix.m[1] + m[1] * matrix.m[5] + m[2] * matrix.m[9] + m[3] * matrix.m[13];
		ret.m[2] = m[0] * matrix.m[2] + m[1] * matrix.m[6] + m[2] * matrix.m[10] + m[3] * matrix.m[14];
		ret.m[3] = m[0] * matrix.m[3] + m[1] * matrix.m[7] + m[2] * matrix.m[11] + m[3] * matrix.m[15];
		ret.m[4] = m[4] * matrix.m[0] + m[5] * matrix.m[4] + m[6] * matrix.m[8] + m[7] * matrix.m[12];
		ret.m[5] = m[4] * matrix.m[1] + m[5] * matrix.m[5] + m[6] * matrix.m[9] + m[7] * matrix.m[13];
		ret.m[6] = m[4] * matrix.m[2] + m[5] * matrix.m[6] + m[6] * matrix.m[10] + m[7] * matrix.m[14];
		ret.m[7] = m[4] * matrix.m[3] + m[5] * matrix.m[7] + m[6] * matrix.m[11] + m[7] * matrix.m[15];
		ret.m[8] = m[8] * matrix.m[0] + m[9] * matrix.m[4] + m[10] * matrix.m[8] + m[11] * matrix.m[12];
		ret.m[9] = m[8] * matrix.m[1] + m[9] * matrix.m[5] + m[10] * matrix.m[9] + m[11] * matrix.m[13];
		ret.m[10] = m[8] * matrix.m[2] + m[9] * matrix.m[6] + m[10] * matrix.m[10] + m[11] * matrix.m[14];
		ret.m[11] = m[8] * matrix.m[3] + m[9] * matrix.m[7] + m[10] * matrix.m[11] + m[11] * matrix.m[15];
		ret.m[12] = m[12] * matrix.m[0] + m[13] * matrix.m[4] + m[14] * matrix.m[8] + m[15] * matrix.m[12];
		ret.m[13] = m[12] * matrix.m[1] + m[13] * matrix.m[5] + m[14] * matrix.m[9] + m[15] * matrix.m[13];
		ret.m[14] = m[12] * matrix.m[2] + m[13] * matrix.m[6] + m[14] * matrix.m[10] + m[15] * matrix.m[14];
		ret.m[15] = m[12] * matrix.m[3] + m[13] * matrix.m[7] + m[14] * matrix.m[11] + m[15] * matrix.m[15];
		return ret;
	}

	Vector4 Multiply(const Point3D& v) const {
		// this * other
		return Vector4{
			v.x * m[0] + v.y * m[1] + v.z * m[2] + m[3],
			v.x * m[4] + v.y * m[5] + v.z * m[6] + m[7],
			v.x * m[8] + v.y * m[9] + v.z * m[10] + m[11],
			v.x * m[12] + v.y * m[13] + v.z * m[14] + m[15]
		};
	}

	Vector3 Multiply(const Vector3& p) const {
		// this * other
		return Vector3{
			p.x * m[0] + p.y * m[1] + p.z * m[2],
			p.x * m[4] + p.y * m[5] + p.z * m[6],
			p.x * m[8] + p.y * m[9] + p.z * m[10],
		};
	}

	static Matrix GetRotationX(const float& theta) {
		Matrix m(1);
		float c = std::cos(theta);
		float s = std::sin(theta);
		m[5] = c;
		m[6] = -s;
		m[9] = s;
		m[10] = c;
		return m;
	}

	static Matrix GetRotationY(const float& theta) {
		Matrix m(1);
		float c = std::cos(theta);
		float s = std::sin(theta);
		m[0] = c;
		m[2] = s;
		m[8] = -s;
		m[10] = c;
		return m;
	}

	static Matrix GetRotationZ(const float& theta) {
		Matrix m(1);
		float c = std::cos(theta);
		float s = std::sin(theta);
		m[0] = c;
		m[1] = -s;
		m[4] = s;
		m[5] = c;
		return m;
	}

	static Matrix GetTranslationMatrix(const float& x, const float& y, const float& z) {
		Matrix m(1);
		m[3] = x;
		m[7] = y;
		m[11] = z;
		return m;
	}

	static Matrix GetTranslationMatrix(const Vector3& vec) {
		Matrix m(1);
		m[3] = vec.x;
		m[7] = vec.y;
		m[11] = vec.z;
		return m;
	}

	static Matrix GetScalingMatrix(const float& x, const float& y, const float& z) {
		Matrix m(1);
		m[0] = x;
		m[5] = y;
		m[10] = z;
		return m;
	}

	static Matrix GetScalingMatrix(const Vector3& vec) {
		Matrix m(1);
		m[0] = vec.x;
		m[5] = vec.y;
		m[10] = vec.z;
		return m;
	}

	Matrix Transpose() const {
		return Matrix(
			a[0][0], a[1][0], a[2][0], a[3][0], 
			a[0][1], a[1][1], a[2][1], a[3][1],
			a[0][2], a[1][2], a[2][2], a[3][2],
			a[0][3], a[1][3], a[2][3], a[3][3]
			);
	}

	Matrix Invert() const {
		Matrix inv;
		inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
		inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
		inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
		inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
		inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
		inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
		inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
		inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
		inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
		inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
		inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
		inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
		inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
		inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
		inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
		inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
		
		float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
		det = 1.0 / det;
		for (int i = 0; i < 16; i++) {
			inv[i] = inv[i] * det;
		}
		return inv;
	}

	static Matrix GetProjectionMatrix(const float& fov, const float& aspect,
		const float& nearV, const float& farV) {
		// camera is y up, looking at z positive, left-handed
		float tmp = 1.f / std::tan(fov * 0.5f);
		float inv = 1.f / (farV - nearV);
		return {
			1.f / aspect * tmp, 0, 0, 0,
			0, tmp, 0, 0,
			0, 0, farV * inv, -farV * nearV * inv,
			0, 0, 1, 0
		};
	}

	static Matrix GetViewMatrix(const Vector3& from, const Vector3& to, const Vector3& up) {
		Vector3 dirRaw = to - from;
		Vector3 dir = { 1,0,0 };
		if (dirRaw.LengthSquare() > 1e-8f) {
			dir = dirRaw.Normalize();
		}
		Vector3 right = up.CrossProduct(dir).Normalize();
		Vector3 up_p = dir.CrossProduct(right).Normalize();
		return {
			right.x, right.y, right.z, -(from.DotProduct(right)),
			up_p.x, up_p.y, up_p.z, -(from.DotProduct(up_p)),
			dir.x, dir.y, dir.z, -(from.DotProduct(dir)),
			0, 0, 0, 1
		};
	}
};