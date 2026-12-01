#include "Shader.h"

bool Shader::CompileFromCode(const std::string& vertexShaderCode, const std::string& pixelShaderCode,
	const std::string& compiledFolder) {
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

	auto compiledVSPath = GetCompiledPath(compiledFolder, "VS");
	auto compiledPSPath = GetCompiledPath(compiledFolder, "PS");
	D3DWriteBlobToFile(vertexShader, compiledVSPath.c_str(), TRUE);
	D3DWriteBlobToFile(pixelShader, compiledPSPath.c_str(), TRUE);
	return true;
}

bool Shader::GetCompiledFile(const std::string& compiledFolder) {
	auto compiledVSPath = GetCompiledPath(compiledFolder, "VS");
	auto compiledPSPath = GetCompiledPath(compiledFolder, "PS");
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
}

void Shader::ReflectConstantBuffers(Core* core, ID3DBlob* shader, std::vector<ConstantBuffer>& out) const {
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

	reflection->Release();
}