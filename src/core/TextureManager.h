#pragma once
#include "Texture.h"
#include <map>
#include "Core.h"
#include <filesystem>
#include <memory>

class TextureManager {
public:
	std::map<std::string, std::unique_ptr<Texture>> textures;

	int Load(Core* core, const std::string& filename) {
		auto it = textures.find(filename);
		if (it != textures.end()) {
			return it->second->heapOffset;
		}
		auto tex = std::make_unique<Texture>(core, filename);
		textures[filename] = std::move(tex);
		return textures[filename]->heapOffset;
	}

	int Find(const std::string& filename) {
		auto it = textures.find(filename);
		if (it != textures.end()) {
			return it->second->heapOffset;
		}
		return -1;
	}

	void Release() {
		textures.clear();
	}
};