#pragma once
#include "Shader.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <filesystem>

class ShaderManager {
private:
	std::unordered_map<std::string, std::unique_ptr<Shader>> shaders;

	std::string GetCompiledFileFolder() const {
		return "./shaders/compiled";
	}

	bool IsShaderFileUpToDate(
		const std::filesystem::path& VSCodePath,
		const std::filesystem::path& PSCodePath,
		const std::filesystem::path& VSFilePath,
		const std::filesystem::path& PSFilePath) const {
		// if files are not exist, return false
		if (!std::filesystem::exists(VSFilePath) || !std::filesystem::exists(PSFilePath)) {
			return false;
		}

		auto VSCodeTime = std::filesystem::last_write_time(VSCodePath);
		auto PSCodeTime = std::filesystem::last_write_time(PSCodePath);
		auto VSFileTime = std::filesystem::last_write_time(VSFilePath);
		auto PSFileTime = std::filesystem::last_write_time(PSFilePath);
		if (VSFileTime >= VSCodeTime && PSFileTime >= PSCodeTime) {
			return true;
		}
		else {
			return false;
		}
	}

public:
	Shader* Load(Core* core, const std::string& vsPath, const std::string& psPath) {
		std::string vsName = std::filesystem::path(vsPath).stem().string();
		std::string psName = std::filesystem::path(psPath).stem().string();
		std::string name = vsName + psName;

		auto it = shaders.find(name);
		if (it != shaders.end()) {
			return it->second.get();
		}

		auto shader = std::make_unique<Shader>();
		shader->name = name;
		
		auto compiledVSPath = shader->GetCompiledPath(GetCompiledFileFolder(), "VS");
		auto compiledPSPath = shader->GetCompiledPath(GetCompiledFileFolder(), "PS");

		if (IsShaderFileUpToDate(vsPath, psPath, compiledVSPath, compiledPSPath)) {
			if (!shader->GetCompiledFile(GetCompiledFileFolder())) {
				if (!shader->CompileFromCode(vsPath, psPath, GetCompiledFileFolder())) {
					shader->Release();
					return nullptr;
				}
			}
		}
		else {
			shader->CompileFromCode(vsPath, psPath, GetCompiledFileFolder());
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