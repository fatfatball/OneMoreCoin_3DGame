#pragma once
#include "Texture.h"
#include <map>
#include "Core.h"
#include <filesystem>

class TextureManager {
public:
	std::map<std::string, Texture*> textures;

	int Load(Core* core, const std::string& filename) {
		auto it = textures.find(filename);
		if (it != textures.end()) {
			return it->second->heapOffset;
		}
		Texture* tex = new Texture(core, filename);
		textures[filename] = tex;
		return tex->heapOffset;
	}

	int Find(const std::string& filename) {
		auto it = textures.find(filename);
		if (it != textures.end()) {
			return it->second->heapOffset;
		}
		return -1;
	}

	void Release() {
		for (auto& [name, tex] : textures) {
			delete tex;
		}
		textures.clear();
	}
};