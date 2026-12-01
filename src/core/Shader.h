#pragma once
#include "ConstantBuffer.h"
#include <vector>
#include <string>
#include <istream>
#include <sstream>
#include <fstream>
#include <filesystem>

// this class stores a vertex shader and a pixel shader
// if a valid .cso compiled file exists, this class will load it.
// when compiling a shader, this class saves the shader files corresponding to the shader code files.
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
	/// <param name="vsName">VS shader name</param>
	/// <param name="psName">PS shader name</param>
	bool CompileFromCode(const std::string& vertexShaderCode, const std::string& pixelShaderCode, 
		const std::string& compiledFolder, const std::string& vsName, const std::string& psName);
	bool GetCompiledFile(const std::string& vertexShaderCode, const std::string& pixelShaderCode, 
		const std::string& compiledFolder, const std::string& vsName, const std::string& psName);
	/// <summary>
	/// apply the new values in constant buffer
	/// </summary>
	/// <param name="core">pointer of core</param>
	void Apply(Core* core);
	void Release();

	std::filesystem::path GetCompiledPath(const std::string& folder, const std::string& filename) const {
		return std::filesystem::path(folder) / (filename + ".cso");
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

	bool IsShaderFileUpToDate(
		const std::filesystem::path& VSCodePath,
		const std::filesystem::path& PSCodePath,
		const std::filesystem::path& VSFilePath,
		const std::filesystem::path& PSFilePath) const;
};