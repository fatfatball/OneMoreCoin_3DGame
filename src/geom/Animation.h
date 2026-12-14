#pragma once
#include "AnimationStructs.h"
#include "AnimationSequence.h"
#include <map>

class Animation {
public:
	std::map<std::string, AnimationSequence> animations;
	Skeleton skeleton;

	void CalcFrame(std::string name, float t, int& frame, float& interpolationFact) {
		animations[name].CalcFrame(t, frame, interpolationFact);
	}

	Matrix InterpolateBoneToGlobal(const std::string name, const Matrix* matrices, const int baseFrame,
		const float interpolationFact, const int boneIndex) {
		return animations[name].InterpolateBoneToGlobal(matrices, baseFrame,
			interpolationFact, &skeleton, boneIndex);
	}

	void CalcFinalTransforms(Matrix* matrices, Matrix* boneGlobals) {
		for (int i = 0; i < BonesSize(); ++i) {
			matrices[i] = matrices[i] * skeleton.bones[i].offset * skeleton.globalInverse;
			boneGlobals[i] = boneGlobals[i] * skeleton.globalInverse;
		}
	}

	int BonesSize() const {
		return skeleton.bones.size();
	}
};