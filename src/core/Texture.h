#pragma once
#include "stb_image.h"
#include <string>
#include "Core.h"

// the texture holder class
class Texture {
public:
	ID3D12Resource* tex;
	int heapOffset;

	Texture(Core* core, const std::string& filename);

	~Texture() {
		if (tex) {
			tex->Release();
			tex = nullptr;
		}
	}

private:
	void AllocateGPUMemory(Core* core, const void* data, const int& width,
		const int& height, const int& channels, const DXGI_FORMAT& format);
};