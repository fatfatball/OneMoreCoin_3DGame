#pragma once
#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include "Core.h"
#include <string>
#include <map>
#include <assert.h>

#pragma comment(lib, "d3d12")
#pragma comment(lib, "dxgi")
#pragma comment(lib, "d3dcompiler.lib")

struct ConstantBufferVariable {
	unsigned int offset;
	unsigned int size;
};

class ConstantBuffer {
public:
	ID3D12Resource* constantBuffer;
	unsigned char* buffer;
	unsigned int cbSizeInBytes;

	std::string name; // buffer name
	std::map<std::string, ConstantBufferVariable> constantBufferData; // variable name, variable offset from start & size

	unsigned int numInstances; // total num of the map
	unsigned int offsetIndex;
	unsigned int maxDrawCalls;

	/// <summary>
	/// create a constant buffer instance.
	/// </summary>
	/// <param name="core">the pointer to the instance of core</param>
	/// <param name="sizeInBytes">size in bytes</param>
	/// <param name="maxDrawcalls">max draw calls, default 1024</param>
	void Create(Core* core, unsigned int sizeInBytes, unsigned int maxDrawCalls = 1024);

	/// <summary>
	/// update this constant buffer's attribute of the name
	/// </summary>
	/// <param name="name">value name</param>
	/// <param name="data">value pointer</param>
	void Update(std::string name, const void* data) {
		auto it = constantBufferData.find(name);
		assert(it != constantBufferData.end());

		ConstantBufferVariable cbVariable = it->second;
		unsigned int offset = offsetIndex * cbSizeInBytes;
		memcpy(&buffer[offset + cbVariable.offset], data, cbVariable.size);
	}


	/// <summary>
	/// helpter function. to get GPU location
	/// </summary>
	D3D12_GPU_VIRTUAL_ADDRESS GetGPUAddress() const {
		return (constantBuffer->GetGPUVirtualAddress() + (offsetIndex * cbSizeInBytes));
	}

	/// <summary>
	/// move to the next buffer for each draw call. simple ring buffer
	/// </summary>
	void Next() {
		offsetIndex++;
		if (offsetIndex >= maxDrawCalls) {
			offsetIndex = 0;
		}
	}

	void Release() {
		if (constantBuffer) {
			if (buffer) {
				constantBuffer->Unmap(0, nullptr);
				buffer = nullptr;
			}
			constantBuffer->Release();
			constantBuffer = nullptr;
		}
	}
};