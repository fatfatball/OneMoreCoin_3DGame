#pragma once
#include "GEMLoader.h"
#include "Mesh.h"
#include "Core.h"
#include <vector>
#include <string>
#include "ShaderManager.h"
#include "PSOManager.h"
#include "TextureManager.h"

class StaticMesh {
public:
	std::vector<Mesh*> meshes;
	// only recording the pointer, not responsible for releasing it
	Shader* shader; 
	PSOManager* psos; 
	TextureManager* textures;
	std::string name;
	float time;
	std::vector<std::string> textureFilenames;

	void Create(Core* core, const std::string& filename, ShaderManager* shaderManager,
		PSOManager* psos, TextureManager* textures) {
		GEMLoader::GEMModelLoader loader;
		std::vector <GEMLoader::GEMMesh> gemmeshes;
		loader.load(filename, gemmeshes);
		name = "TestMesh";
		shader = shaderManager->Load(core, "./shaders/MeshVertexShader.txt", "./shaders/MeshPixelShader.txt");
		this->textures = textures;

		for (int i = 0; i < gemmeshes.size(); ++i) {
			Mesh* mesh = new Mesh();
			std::vector <STATIC_VERTEX> vertices;
			for (int j = 0; j < gemmeshes[i].verticesStatic.size(); ++j) {
				STATIC_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
				vertices.push_back(v);
			}
			textureFilenames.push_back(gemmeshes[i].material.find("albedo").getValue());
			textures->Load(core, textureFilenames.back());
			mesh->Init(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);
		}

		this->psos = psos;
		psos->CreatePSO(core, name, shader->vertexShader,
			shader->pixelShader, meshes[0]->inputLayoutDesc);
		time = 0;
	}

	void Draw(Core* core, const float& dt) {
		time += dt;
		Vector3 from = Vector3(11 * cos(time), 5, 11 * sinf(time));
		Matrix view = Matrix::GetViewMatrix(from, Vector3(0, 1, 0), Vector3(0, 1, 0));
		Matrix world = Matrix::GetScalingMatrix(0.01f, 0.01f, 0.01f);
		Matrix projection = Matrix::GetProjectionMatrix(PI / 2.f, 4.f / 3.f, 0.1f, 100.f);
		Matrix VP = projection.Multiply(view);

		core->BeginRenderPass();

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
			meshes[i]->Draw(core);
		}
	}

	void CleanUp() {
		for (int i = 0; i < meshes.size(); ++i) {
			meshes[i]->Release();
			delete meshes[i];
		}
		meshes.clear();
	}
};