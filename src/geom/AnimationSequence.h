#pragma once
#include "AnimationStructs.h"
#include <cmath>

struct AnimationFrame {
	std::vector<Vector3> positions;
	std::vector<Quaternion> rotations;
	std::vector<Vector3> scales;
};

class AnimationSequence {
public:
	std::vector<AnimationFrame> frames;
	float ticksPerSecond = 30.f;

	Vector3 Interpolate(const Vector3& p1, const Vector3& p2, const float& t) const {
		return ((p1 * (1.0f - t)) + (p2 * t));
	}

	Quaternion Interpolate(const Quaternion& q1, const Quaternion& q2, const float& t) const {
		return Quaternion::Slerp(q1, q2, t);
	}

	float Duration() const {
		return ((float)frames.size() / ticksPerSecond);
	}

	void CalcFrame(const float& t, int& frame, float& interpolationFact) const {
		interpolationFact = t * ticksPerSecond;
		frame = (int)floorf(interpolationFact);
		interpolationFact = interpolationFact - (float)frame;
		frame = std::fmin(frame, frames.size() - 1);
	}

	int NextFrame(const int& frame) const {
		return std::fmin(frame + 1, frames.size() - 1);
	}

	Matrix InterpolateBoneToGlobal(const Matrix* matrices, const int& baseFrame, const float& interpolationFact,
		Skeleton* skeleton, int boneIndex) {
		Matrix scale = Matrix::GetScalingMatrix(Interpolate(frames[baseFrame].scales[boneIndex],
			frames[NextFrame(baseFrame)].scales[boneIndex], interpolationFact));
		Matrix rotation = Interpolate(frames[baseFrame].rotations[boneIndex],
			frames[NextFrame(baseFrame)].rotations[boneIndex], interpolationFact).ToMatrix();
		Matrix translation = Matrix::GetTranslationMatrix(Interpolate(frames[baseFrame].positions[boneIndex],
			frames[NextFrame(baseFrame)].positions[boneIndex], interpolationFact));
		Matrix local = translation * rotation * scale;
		if (skeleton->bones[boneIndex].parentIndex > -1) {
			Matrix global = matrices[skeleton->bones[boneIndex].parentIndex] * local;
			return global;
		}
		return local;
	}
};