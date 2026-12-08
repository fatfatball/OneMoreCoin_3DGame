#pragma once
#include <string>
#include <functional>
#include <vector>

class AnimationController;

struct AnimationTransition {
	std::string targetStateName;
	std::function<bool(const AnimationController*)> condition;
	int priority = 0;
};

class BaseAnimationState {
public:
	AnimationController* controller; // record, not own
	std::string stateName;
	std::string animationName;
	bool isLoop = true;
	float speed = 1.0f;
	std::vector<AnimationTransition> transitions;

	BaseAnimationState(AnimationController* controller) : controller(controller) {}

	virtual ~BaseAnimationState() = default;
	virtual void OnEnter() {}
	virtual void FixedUpdate(const float& dt) {}
	virtual void Update(const float& dt) {}
	virtual void OnExit() {}

	void AddTransition(const std::string& targetStateName,
		const std::function<bool(const AnimationController*)>&& condition, const int& priority = 0) {
		transitions.push_back({targetStateName, condition, priority});
	}
};