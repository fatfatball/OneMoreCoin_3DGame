#pragma once
#include "Animation.h"

class AnimationInstance {
public:
	Animation* animation;
	std::string currentAnimation;
	float t;
	Matrix matrices[256]; // skinning matrices, may overflow
	Matrix boneGlobals[256]; // bone global matrices, to do attached meshes.

	AnimationInstance() {
		animation = new Animation();
		t = 0;
	}

	~AnimationInstance() {
		delete animation;
	}

	void ResetAnimationTime() {
		t = 0;
	}

	bool AnimationFinished() {
		if (t > animation->animations[currentAnimation].Duration()) {
			return true;
		}
		return false;
	}

	void Update(std::string name, float dt) {
		if (name == currentAnimation) {
			t += dt;
		}
		else {
			currentAnimation = name; t = 0;
		}

		if (AnimationFinished()) {
			ResetAnimationTime();
		}
		int frame = 0;
		float interpolationFact = 0;
		animation->CalcFrame(name, t, frame, interpolationFact);
		for (int i = 0; i < animation->BonesSize(); ++i) {
			matrices[i] = animation->InterpolateBoneToGlobal(name, matrices, frame, interpolationFact, i);
			boneGlobals[i] = matrices[i];
		}
		animation->CalcFinalTransforms(matrices, boneGlobals);
	}
};