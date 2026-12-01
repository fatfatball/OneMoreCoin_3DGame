#pragma once
#include <iostream>
#include <cmath>

// left-handed, column vector
class Vector3 {
public:
	union {
		float v[3];
		struct { float x, y, z; };
	};

	Vector3() : x(0), y(0), z(0) {}

	Vector3(const float& xx, const float& yy, const float& zz) 
		: x(xx), y(yy), z(zz) {}

	float& operator[](int index) {
		return v[index];
	}

	float operator[](int index) const {
		return v[index];
	}

	Vector3 operator+(const Vector3& other) const {
		return Vector3(x + other.x, y + other.y, z + other.z);
	}

	Vector3& operator+=(const Vector3& other) {
		x += other.x;
		y += other.y;
		z += other.z;
		return *this;
	}

	Vector3 operator-(const Vector3& other) const {
		return Vector3(x - other.x, y - other.y, z - other.z);
	}

	Vector3& operator-=(const Vector3& other) {
		x -= other.x;
		y -= other.y;
		z -= other.z;
		return *this;
	}

	Vector3 operator*(const Vector3& other) const {
		return Vector3{ x * other.x, y * other.y, z * other.z };
	}

	Vector3& operator*=(const Vector3& other) {
		x *= other.x;
		y *= other.y;
		z *= other.z;
		return *this;
	}

	Vector3 operator*(const float& val) const {
		return Vector3{ x * val, y * val, z * val };
	}

	friend Vector3 operator*(const float& val, const Vector3& vec) {
		return vec * val;
	}

	Vector3& operator*=(const float& val) {
		x *= val;
		y *= val;
		z *= val;
		return *this;
	}

	Vector3 operator/(const Vector3& other) const {
		return Vector3{ x / other.x, y / other.y, z / other.z };
	}

	Vector3 operator/(const float& val) const {
		return Vector3{ x / val, y / val, z / val };
	}

	Vector3& operator/=(const Vector3& other) {
		x /= other.x;
		y /= other.y;
		z /= other.z;
		return *this;
	}

	Vector3& operator/=(const float& val) {
		x /= val;
		y /= val;
		z /= val;
		return *this;
	}

	friend std::ostream& operator<<(std::ostream& os, const Vector3& vec) {
		os << '{' << '\t' << vec.x << ",\n\t" << vec.y << ",\n\t" << vec.z << "\t}\n";
		return os;
	}

	float Length() const {
		return std::sqrtf(x * x + y * y + z * z);
	}

	float LengthSquare() const {
		return x * x + y * y + z * z;
	}

	Vector3 Normalize() const {
		float len = 1.0f / std::sqrtf(x * x + y * y + z * z);
		return Vector3(x * len, y * len, z * len);
	}

	float NormalizeGetLength() {
		float length = std::sqrtf(x * x + y * y + z * z);
		float len = 1.0f / length;
		x *= len; y *= len; z *= len;
		return length;
	}

	float DotProduct(const Vector3& other) const {
		return x * other.x + y * other.y + z * other.z;
	}

	Vector3 CrossProduct(const Vector3& other) const {
		return Vector3{
			y * other.z - z * other.y,
			z * other.x - x * other.z,
			x * other.y - y * other.x
		};
	}
};