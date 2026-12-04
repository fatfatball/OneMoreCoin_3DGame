#pragma once
#include "Mesh.h"
#include "Core.h"
#include "PSOManager.h"
#include "Shader.h"
#include "ShaderManager.h"
#include <string>
#include "Mymath.h"

// only for test
class Plane {
public:
	Mesh mesh;
	Shader* shader;
	PSOManager* psos;
	float time;
	std::string name;

	void Create(Core* core, ShaderManager* shaderManager, PSOManager* psos) {
		name = "Plane";
		std::vector <STATIC_VERTEX> vertices;
		vertices.push_back(Mesh::AddVertex(Vector3(-1, 0, -1), Vector3(0, 1, 0), 0, 0));
		vertices.push_back(Mesh::AddVertex(Vector3(1, 0, -1), Vector3(0, 1, 0), 1, 0));
		vertices.push_back(Mesh::AddVertex(Vector3(-1, 0, 1), Vector3(0, 1, 0), 0, 1));
		vertices.push_back(Mesh::AddVertex(Vector3(1, 0, 1), Vector3(0, 1, 0), 1, 1));
		std::vector <unsigned int> indices;
		indices.push_back(2); indices.push_back(1); indices.push_back(0);
		indices.push_back(1); indices.push_back(2); indices.push_back(3);
		mesh.Init(core, vertices, indices);

		shader = shaderManager->Load(core, "./shaders/MeshVertexShader.txt", "./shaders/MeshPixelShader.txt");
		this->psos = psos;
		psos->CreatePSO(core, name, shader->vertexShader,
			shader->pixelShader, mesh.inputLayoutDesc);
		time = 0;
	}

	void Draw(Core* core, const float& dt) {
		time += dt;
		Vector3 from = Vector3(11 * cos(time), 5, 11 * sinf(time));
		Matrix view = Matrix::GetViewMatrix(from, Vector3(0, 1, 0), Vector3(0, 1, 0));
		Matrix world = Matrix(1);
		Matrix projection = Matrix::GetProjectionMatrix(PI/2.f, 4.f/3.f, 0.1f, 100.f);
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
		mesh.Draw(core);
	}

	void CleanUp() {
		mesh.Release();
	}
};