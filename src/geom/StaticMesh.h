#pragma once
#include "GEMLoader.h"
#include "Mesh.h"
#include "Core.h"
#include <vector>
#include <string>
#include "ShaderManager.h"
#include "PSOManager.h"
#include "TextureManager.h"
#include "Camera.h"
#include "MyMath.h"
#include "BaseMeshObj.h"

class StaticMesh : public BaseMeshObj {
public:
	std::vector<Mesh*> meshes;
	// only recording the pointer, not responsible for releasing it
	Shader* shader; 
	PSOManager* psos; 
	TextureManager* textures;
	std::string name;
	std::vector<std::string> textureFilenames;
	std::vector<std::string> normalTextureFilenames;

	~StaticMesh() {
		CleanUp();
	}

	void LoadMesh(Core* core, const std::string& filename, TextureManager* textures) override {
		GEMLoader::GEMModelLoader loader;
		std::vector<GEMLoader::GEMMesh> gemmeshes;
		loader.load(filename, gemmeshes);

		for (int i = 0; i < gemmeshes.size(); ++i) {
			Mesh* mesh = new Mesh();
			std::vector<STATIC_VERTEX> vertices;
			for (int j = 0; j < gemmeshes[i].verticesStatic.size(); ++j) {
				STATIC_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
				vertices.push_back(v);
			}
			textureFilenames.push_back(gemmeshes[i].material.find("albedo").getValue());
			normalTextureFilenames.push_back(gemmeshes[i].material.find("nh").getValue());
			textures->Load(core, textureFilenames.back());
			textures->Load(core, normalTextureFilenames.back());
			mesh->Init(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);
		}
	}

	void Create(Core* core, const std::string& filename, ShaderManager* shaderManager,
		PSOManager* psos, TextureManager* textures, const std::string& name) {
		LoadMesh(core, filename, textures);

		this->textures = textures;
		this->name = name;
		shader = shaderManager->Load(core, "./shaders/MeshVertexShader.txt", "./shaders/MeshPixelShader.txt");
		this->psos = psos;
		psos->CreatePSO(core, name, shader->vertexShader,
			shader->pixelShader, meshes[0]->inputLayoutDesc);
	}

	void Create(Core* core, const std::string& filename, ShaderManager* shaderManager,
		PSOManager* psos, TextureManager* textures, const std::string& name,
		const std::string& VSPath, const std::string& PSPath) {
		LoadMesh(core, filename, textures);

		this->textures = textures;
		this->name = name;
		shader = shaderManager->Load(core, VSPath, PSPath);
		this->psos = psos;
		psos->CreatePSO(core, name, shader->vertexShader,
			shader->pixelShader, meshes[0]->inputLayoutDesc);
	}

	void Draw(Core* core, const Camera* camera, const Matrix& world) override {
		Matrix view = camera->GetViewMatrix();
		Matrix projection = Matrix::GetProjectionMatrix(camera->fov, camera->aspectRatio, camera->nearPlane, camera->farPlane);
		Matrix VP = projection.Multiply(view);

		for (auto& cb : shader->vsConstantBuffers) {
			// do something
			cb.Update("W", &world);
			cb.Update("VP", &VP);
		}
		for (auto& cb : shader->psConstantBuffers) {
			// do something
		}

		shader->Apply(core);
		psos->Bind(core, name);
		for (int i = 0; i < meshes.size(); ++i) {
			int heapOffset = textures->Find(textureFilenames[i]);
			if (heapOffset >= 0) {
				shader->UpdateTexturePS(core, "tex", heapOffset);
			}
			heapOffset = textures->Find(normalTextureFilenames[i]);
			if (heapOffset >= 0) {
				shader->UpdateTexturePS(core, "normalTex", heapOffset);
			}
			meshes[i]->Draw(core);
		}
	}

	void CleanUp() override {
		for (int i = 0; i < meshes.size(); ++i) {
			meshes[i]->Release();
			delete meshes[i];
		}
		meshes.clear();
	}
};