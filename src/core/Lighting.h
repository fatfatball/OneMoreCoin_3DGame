#pragma once
#include "MyMath.h"

struct DirectionalLight {
	Vector3 direction; // pointing to the sun, normalized
	Vector3 color;
	float intensity;
};

struct SkyLight {
	Vector3 skyColor;
	float intensity;
};

struct LightingConstants {
	Vector4 sunDirectionIntensity; // xyz: dir, w: intensity
	Vector4 sunColor;
	Vector4 skyColorIntensity; // xyz: color, w: intensity
};

class Lighting {
public:
	DirectionalLight sun;
	SkyLight sky;

	Lighting() {
		sun.direction = Vector3(0.4, 1, 0.4).Normalize();
		sun.color = Vector3(1,1,1);
		sun.intensity = 1;

		sky.skyColor = Vector3(0.3,0.3,0.3);
		sky.intensity = 0.7;
	}

	void SetSunAngles(const float& yaw, const float& pitch) {
		sun.direction = Vector3(
			cosf(pitch) * sinf(yaw),
			sinf(pitch),
			cosf(pitch) * cosf(yaw)
		).Normalize();
	}

	LightingConstants BuildLightingConstants() const {
		LightingConstants res;
		Vector3 dir = sun.direction;
		res.sunDirectionIntensity = {dir, sun.intensity};
		res.sunColor = { sun.color, 1.f };
		res.skyColorIntensity = { sky.skyColor, sky.intensity };
		return res;
	}
};