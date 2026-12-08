#pragma once
#include "BaseAnimationState.h"
#include <memory>
#include <string>
#include "AnimatedMesh.h"
#include <unordered_map>

// FSM + transition table
class AnimationController {
public:
	AnimatedMesh* mesh;
	std::unordered_map<std::string, std::unique_ptr<BaseAnimationState>> states;
	BaseAnimationState* currentState;
	std::string nextStateName;
	bool isPendingStateChange = false;

	std::unordered_map<std::string, bool> boolParams;
	std::unordered_map<std::string, float> floatParams;

	void Create(AnimatedMesh* mesh){
		this->mesh = mesh;
	}

	void AddState(std::unique_ptr<BaseAnimationState>&& state) {
		std::string name = state->stateName;
		states[name] = std::move(state);
	}

	void SetInitialState(const std::string& name) {
		auto it = states.find(name);
		if (it == states.end()) {
			return;
		}

		currentState = it->second.get();
		currentState->OnEnter();
		mesh->Update(0.f, currentState->animationName);
	}
	
	/// <summary>
	/// mark the next state, and wait until the end of update to change it.
	/// </summary>
	/// <param name="name"></param>
	void ChangeState(const std::string& name) {
		if (name == currentState->stateName) {
			return;
		}

		isPendingStateChange = true;
		nextStateName = name;
	}

	void ApplyStateChange() {
		if (!isPendingStateChange) {
			return;
		}
		
		auto it = states.find(nextStateName);
		if (it == states.end()) {
			return;
		}

		BaseAnimationState* next = it->second.get();
		if (currentState) {
			currentState->OnExit();
		}
		currentState = next;
		currentState->OnEnter();
		mesh->Update(0.f, currentState->animationName);

		isPendingStateChange = false;
	}

	void EvaluateTransitions() {
		AnimationTransition* best = nullptr;

		for (auto& transition : currentState->transitions) {
			if (!transition.condition(this)) {
				continue;
			}

			if (!best || transition.priority > best->priority) {
				best = &transition;
			}
		}

		if (best) {
			ChangeState(best->targetStateName);
		}
	}

	void FixedUpdate(const float& dt) {
		if (currentState) {
			currentState->FixedUpdate(dt);
		}
	}

	void Update(const float& dt) {
		EvaluateTransitions();

		if (currentState) {
			currentState->Update(dt);
			if (mesh) {
				mesh->Update(dt * currentState->speed, currentState->animationName);
			}
		}

		ApplyStateChange();
	}

	void SetBool(const std::string& name, const bool& value) {
		boolParams[name] = value;
	}

	void SetFloat(const std::string& name, const float& value) {
		floatParams[name] = value;
	}

	bool GetBool(const std::string& name) const {
		auto it = boolParams.find(name);
		if (it != boolParams.end()) {
			return it->second;
		}
		else {
			return false;
		}
	}

	float GetFloat(const std::string& name) const {
		auto it = floatParams.find(name);
		if (it != floatParams.end()) {
			return it->second;
		}
		else {
			return 0.f;
		}
	}
};
