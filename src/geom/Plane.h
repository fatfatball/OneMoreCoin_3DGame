#pragma once
#include "Mesh.h"
#include "Core.h"
#include "PSOManager.h"
#include "Shader.h"
#include "ShaderManager.h"
#include <string>
#include "Mymath.h"
#include "Camera.h"
#include "BaseMeshObj.h"

// a simple plane, centered at the origin, edge length 2, facing up
class Plane : public BaseMeshObj {
public:
	Mesh mesh;
	Shader* shader;
	PSOManager* psos;
	std::string name;

	void LoadMesh(Core* core, const std::string& filename, TextureManager* textures) override {
		std::vector<STATIC_VERTEX> vertices;
		vertices.push_back(Mesh::AddVertex(Vector3(-1, 0, -1), Vector3(0, 1, 0), 0, 0));
		vertices.push_back(Mesh::AddVertex(Vector3(1, 0, -1), Vector3(0, 1, 0), 1, 0));
		vertices.push_back(Mesh::AddVertex(Vector3(-1, 0, 1), Vector3(0, 1, 0), 0, 1));
		vertices.push_back(Mesh::AddVertex(Vector3(1, 0, 1), Vector3(0, 1, 0), 1, 1));
		std::vector <unsigned int> indices;
		indices.push_back(2); indices.push_back(1); indices.push_back(0);
		indices.push_back(1); indices.push_back(2); indices.push_back(3);
		mesh.Init(core, vertices, indices);
	}

	void Create(Core* core, ShaderManager* shaderManager, PSOManager* psos, const std::string& name) {
		LoadMesh(core, "", nullptr);

		this->name = name;
		shader = shaderManager->Load(core, "./shaders/MeshVertexShader.txt", "./shaders/PixelShader.txt");
		this->psos = psos;
		psos->CreatePSO(core, name, shader->vertexShader,
			shader->pixelShader, mesh.inputLayoutDesc);
	}

	void Draw(Core* core, const Camera* camera, const Matrix& world) override {
		Matrix view = camera->GetViewMatrix();
		Matrix projection = Matrix::GetProjectionMatrix(camera->fov, camera->aspectRatio, camera->nearPlane, camera->farPlane);
		Matrix VP = projection.Multiply(camera->GetViewMatrix());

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
		mesh.Draw(core);
	}

	void CleanUp() override {
		mesh.Release();
	}
};