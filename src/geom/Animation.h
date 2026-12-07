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

	Matrix InterpolateBoneToGlobal(std::string name, Matrix* matrices, int baseFrame, float
		interpolationFact, int boneIndex) {
		return animations[name].InterpolateBoneToGlobal(matrices, baseFrame,
			interpolationFact, &skeleton, boneIndex);
	}

	void CalcFinalTransforms(Matrix* matrices) {
		for (int i = 0; i < BonesSize(); ++i) {
			matrices[i] = matrices[i] * skeleton.bones[i].offset * skeleton.globalInverse;
		}
	}

	int BonesSize() const {
		return skeleton.bones.size();
	}
};