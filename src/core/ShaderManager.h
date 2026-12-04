#pragma once
#include "Shader.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <filesystem>

// manage the shaders used in this game.
// cannot automatically remove the unused shaders
// the shaders are considered same when using the same VS and PS code files.
// if any of the files are different, two shaders are considered different and stored seperately in ram
class ShaderManager {
private:
	std::unordered_map<std::string, std::unique_ptr<Shader>> shaders;

	std::string GetCompiledFileFolder() const {
		return "./shaders/compiled";
	}

public:
	Shader* Load(Core* core, const std::string& vsPath, const std::string& psPath) {
		std::string vsName = std::filesystem::path(vsPath).stem().string();
		std::string psName = std::filesystem::path(psPath).stem().string();
		std::string name = vsName + "_" + psName;

		auto it = shaders.find(name);
		if (it != shaders.end()) {
			return it->second.get();
		}

		auto shader = std::make_unique<Shader>();
		shader->name = name;

		if (!shader->GetCompiledFile(vsPath, psPath, GetCompiledFileFolder(), vsName, psName)) {
			if (!shader->CompileFromCode(vsPath, psPath, GetCompiledFileFolder(), vsName, psName)) {
				shader->Release();
				return nullptr;
			}
		}

		shader->Reflect(core);

		Shader* res = shader.get();
		shaders.emplace(name, std::move(shader));
		return res;
	}

	Shader* Get(const std::string& name) {
		auto it = shaders.find(name);
		if (it == shaders.end()) {
			return nullptr;
		}
		return it->second.get();
	}

	void Release() {
		for (auto& [name, shader] : shaders) {
			shader->Release();
		}
		shaders.clear();
	}
};