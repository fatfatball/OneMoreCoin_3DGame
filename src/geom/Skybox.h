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
#include "Sphere.h"

class Skybox : public BaseMeshObj {
public:
	Sphere mesh;

	Shader* shader;
	PSOManager* psos;
	TextureManager* textures;
	std::string name;
	std::string textureFilename;

	~Skybox() {
		CleanUp();
	}

	void LoadMesh(Core* core, const std::string& filename, TextureManager* textures) override {
		mesh.LoadMesh(core, filename, textures);
		textureFilename = "./assets/skybox.png";
		textures->Load(core, textureFilename);
	}

	void Create(Core* core, const std::string& filename, ShaderManager* shaderManager,
		PSOManager* psos, TextureManager* textures, const std::string& name) {
		LoadMesh(core, filename, textures);
		this->textures = textures;
		this->name = name;
		shader = shaderManager->Load(core, "./shaders/MeshVertexShader.txt", "./shaders/SkyboxPS.txt");
		this->psos = psos;
		psos->CreatePSO(core, name, shader->vertexShader,
			shader->pixelShader, mesh.mesh.inputLayoutDesc);
	}

	void Draw(Core* core, const Camera* camera, const Matrix& world) override {
		float radius = camera->farPlane * 0.99f;
		Matrix W = Matrix::GetTranslationMatrix(camera->globalPosition)
			* Matrix::GetScalingMatrix(radius, radius, radius);
		Matrix view = camera->GetViewMatrix();
		Matrix projection = Matrix::GetProjectionMatrix(camera->fov, camera->aspectRatio, camera->nearPlane, camera->farPlane);
		Matrix VP = projection.Multiply(view);

		for (auto& cb : shader->vsConstantBuffers) {
			// do something
			cb.Update("W", &W);
			cb.Update("VP", &VP);
		}
		for (auto& cb : shader->psConstantBuffers) {
			// do something
		}

		shader->Apply(core);
		psos->Bind(core, name);
		int heapOffset = textures->Find(textureFilename);
		if (heapOffset >= 0) {
			shader->UpdateTexturePS(core, "tex", heapOffset);
		}
		mesh.mesh.Draw(core);
	}

	void CleanUp() override {
		mesh.CleanUp();
	}
};