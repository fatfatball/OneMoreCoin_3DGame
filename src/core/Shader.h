#pragma once
#include "ConstantBuffer.h"
#include <vector>
#include <string>
#include <istream>
#include <sstream>
#include <fstream>
#include <filesystem>

class Shader {
public:
	std::string name; // different shaders should have different names
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;
	std::vector<ConstantBuffer> vsConstantBuffers;
	std::vector<ConstantBuffer> psConstantBuffers;

	void Reflect(Core* core) {
		ReflectConstantBuffers(core, vertexShader, vsConstantBuffers);
		ReflectConstantBuffers(core, pixelShader, psConstantBuffers);
	}

	/// <summary>
	/// compile the shader codes, store them in this class
	/// </summary>
	/// <param name="vertexShaderCode">vertex shader code file path</param>
	/// <param name="pixelShaderCode">pixel shader code file path</param>
	/// <param name="compiledFolder">compiled shader folder path</param>
	bool CompileFromCode(const std::string& vertexShaderCode, const std::string& pixelShaderCode, 
		const std::string& compiledFolder);
	bool GetCompiledFile(const std::string& compiledFolder);
	/// <summary>
	/// apply the new values in constant buffer
	/// </summary>
	/// <param name="core">pointer of core</param>
	void Apply(Core* core);
	void Release();

	std::filesystem::path GetCompiledPath(const std::string& folder, const std::string& stage) const {
		return std::filesystem::path(folder) / (name + stage + ".cso");
	}

private:
	void ReflectConstantBuffers(Core* core, ID3DBlob* shader,
		std::vector<ConstantBuffer>& out) const;

	std::string GetShaderFile(const std::string& filename) const {
		std::ifstream file(filename);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}
};