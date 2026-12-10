#include "Shader.h"

bool Shader::CompileFromCode(const std::string& vertexShaderCode, const std::string& pixelShaderCode,
	const std::string& compiledFolder, const std::string& vsName, const std::string& psName) {
	std::string vertexShaderStr = GetShaderFile(vertexShaderCode);
	std::string pixelShaderStr = GetShaderFile(pixelShaderCode);
	ID3DBlob* status;

	HRESULT hr = D3DCompile(vertexShaderStr.c_str(), strlen(vertexShaderStr.c_str()), NULL,
		NULL, NULL, "VS", "vs_5_0", 0, 0, &vertexShader, &status);
	if (FAILED(hr)) {
		MessageBoxA(NULL, (char*)status->GetBufferPointer(), "vertex shader compile error", 0);
		return false;
	}

	hr = D3DCompile(pixelShaderStr.c_str(), strlen(pixelShaderStr.c_str()), NULL, NULL,
		NULL, "PS", "ps_5_0", 0, 0, &pixelShader, &status);
	if (FAILED(hr)) {
		MessageBoxA(NULL, (char*)status->GetBufferPointer(), "pixel shader compile error", 0);
		return false;
	}

	auto compiledVSPath = GetCompiledPath(compiledFolder, vsName);
	auto compiledPSPath = GetCompiledPath(compiledFolder, psName);
	D3DWriteBlobToFile(vertexShader, compiledVSPath.c_str(), TRUE);
	D3DWriteBlobToFile(pixelShader, compiledPSPath.c_str(), TRUE);
	return true;
}

bool Shader::GetCompiledFile(const std::string& vertexShaderCode, const std::string& pixelShaderCode, 
	const std::string& compiledFolder, const std::string& vsName, const std::string& psName) {
	auto compiledVSPath = GetCompiledPath(compiledFolder, vsName);
	auto compiledPSPath = GetCompiledPath(compiledFolder, psName);

	if (!IsShaderFileUpToDate(vertexShaderCode, pixelShaderCode, compiledVSPath, compiledPSPath)) {
		return false;
	}

	auto hr = D3DReadFileToBlob(compiledVSPath.c_str(), &vertexShader);
	if (FAILED(hr)) {
		return false;
	}
	hr = D3DReadFileToBlob(compiledPSPath.c_str(), &pixelShader);
	if (FAILED(hr)) {
		vertexShader->Release();
		vertexShader = nullptr;
		return false;
	}
	return true;
}

void Shader::Apply(Core* core) {
	for (auto& cb : vsConstantBuffers) {
		core->GetCommandList()->SetGraphicsRootConstantBufferView(0, cb.GetGPUAddress());
		cb.Next();
	}

	for (auto& cb : psConstantBuffers) {
		core->GetCommandList()->SetGraphicsRootConstantBufferView(1, cb.GetGPUAddress());
		cb.Next();
	}
}

void Shader::Release() {
	for (auto& cb : vsConstantBuffers) {
		cb.Release();
	}
	for (auto& cb : psConstantBuffers) {
		cb.Release();
	}

	vsConstantBuffers.clear();
	psConstantBuffers.clear();
	if (vertexShader) {
		vertexShader->Release();
		vertexShader = nullptr;
	}
	if (pixelShader) {
		pixelShader->Release();
		pixelShader = nullptr;
	}
	textureBindPoints.clear();
}

void Shader::UpdateTexturePS(Core* core, std::string name, int heapOffset) {
	auto it = textureBindPoints.find(name);
	if (it == textureBindPoints.end()) {
		MessageBoxA(NULL, ("texture " + name + " not found in shader " + this->name).c_str(),
			"texture not found", 0);
		return;
	}

	UINT bindPoint = it->second;
	D3D12_GPU_DESCRIPTOR_HANDLE handle = core->srvHeap.gpuHandle;
	handle.ptr = handle.ptr + (UINT64)(heapOffset - bindPoint) * (UINT64)core->srvHeap.incrementSize;
	core->GetCommandList()->SetGraphicsRootDescriptorTable(2, handle);
}

void Shader::ReflectConstantBuffers(Core* core, ID3DBlob* shader, std::vector<ConstantBuffer>& out, bool isPixelShader) {
	// reflect shaders and get details
	ID3D12ShaderReflection* reflection;
	HRESULT hr = D3DReflect(shader->GetBufferPointer(), shader->GetBufferSize(), IID_PPV_ARGS(&reflection));
	if (FAILED(hr)) {
		MessageBoxA(NULL, "code reflection error in ShaderHolder.", "code reflection error", 0);
	}

	D3D12_SHADER_DESC desc;
	reflection->GetDesc(&desc);

	// Get details about i’th constant buffer
	// Iterate over variables in constant buffer
	// Fill in details for each variable
	for (int i = 0; i < desc.ConstantBuffers; ++i) {
		ConstantBuffer buffer;
		ID3D12ShaderReflectionConstantBuffer* constantBuffer = reflection->GetConstantBufferByIndex(i);
		D3D12_SHADER_BUFFER_DESC cbDesc;
		constantBuffer->GetDesc(&cbDesc);

		if (std::string(cbDesc.Name) == "LightingBuffer") {
			continue;
		}

		buffer.Create(core, cbDesc.Size);
		buffer.name = cbDesc.Name;
		unsigned int totalSize = 0;
		for (int j = 0; j < cbDesc.Variables; ++j) {
			ID3D12ShaderReflectionVariable* var = constantBuffer->GetVariableByIndex(j);
			D3D12_SHADER_VARIABLE_DESC vDesc;
			var->GetDesc(&vDesc);
			ConstantBufferVariable bufferVariable;
			bufferVariable.offset = vDesc.StartOffset;
			bufferVariable.size = vDesc.Size;
			buffer.constantBufferData.insert({ vDesc.Name , bufferVariable });
			totalSize += bufferVariable.size;
		}
		out.push_back(buffer);
	}

	if (isPixelShader) {
		// find the slots of the textures used in this shader
		for (int i = 0; i < desc.BoundResources; ++i) {
			D3D12_SHADER_INPUT_BIND_DESC bindDesc;
			reflection->GetResourceBindingDesc(i, &bindDesc);
			if (bindDesc.Type == D3D_SIT_TEXTURE) {
				textureBindPoints.insert({ bindDesc.Name, bindDesc.BindPoint });
			}
		}
	}

	reflection->Release();
}

bool Shader::IsShaderFileUpToDate(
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
