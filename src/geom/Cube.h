#pragma once
#include "MyMath.h"
#include "Vertex.h"
#include <vector>
#include "Core.h"
#include "ShaderManager.h"
#include "PSOManager.h"
#include "Mesh.h"

// only for test
class Cube {
public:
	Mesh mesh;
	Shader* shader;
	PSOManager* psos;
	std::string name;
	float time;

	void Create(Core* core, ShaderManager* shaderManager, PSOManager* psos) {
		name = "Cube";
		std::vector<STATIC_VERTEX> vertices;
		Vector3 p0 = Vector3(-1.0f, -1.0f, -1.0f);
		Vector3 p1 = Vector3(1.0f, -1.0f, -1.0f);
		Vector3 p2 = Vector3(1.0f, 1.0f, -1.0f);
		Vector3 p3 = Vector3(-1.0f, 1.0f, -1.0f);
		Vector3 p4 = Vector3(-1.0f, -1.0f, 1.0f);
		Vector3 p5 = Vector3(1.0f, -1.0f, 1.0f);
		Vector3 p6 = Vector3(1.0f, 1.0f, 1.0f);
		Vector3 p7 = Vector3(-1.0f, 1.0f, 1.0f);
		vertices.push_back(Mesh::AddVertex(p0, Vector3(0.0f, 0.0f, -1.0f), 0.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p1, Vector3(0.0f, 0.0f, -1.0f), 1.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p2, Vector3(0.0f, 0.0f, -1.0f), 1.0f, 0.0f));
		vertices.push_back(Mesh::AddVertex(p3, Vector3(0.0f, 0.0f, -1.0f), 0.0f, 0.0f));
		vertices.push_back(Mesh::AddVertex(p5, Vector3(0.0f, 0.0f, 1.0f), 0.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p4, Vector3(0.0f, 0.0f, 1.0f), 1.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p7, Vector3(0.0f, 0.0f, 1.0f), 1.0f, 0.0f));
		vertices.push_back(Mesh::AddVertex(p6, Vector3(0.0f, 0.0f, 1.0f), 0.0f, 0.0f));
		vertices.push_back(Mesh::AddVertex(p4, Vector3(-1.0f, 0.0f, 0.0f), 0.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p0, Vector3(-1.0f, 0.0f, 0.0f), 1.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p3, Vector3(-1.0f, 0.0f, 0.0f), 1.0f, 0.0f));
		vertices.push_back(Mesh::AddVertex(p7, Vector3(-1.0f, 0.0f, 0.0f), 0.0f, 0.0f));
		vertices.push_back(Mesh::AddVertex(p1, Vector3(1.0f, 0.0f, 0.0f), 0.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p5, Vector3(1.0f, 0.0f, 0.0f), 1.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p6, Vector3(1.0f, 0.0f, 0.0f), 1.0f, 0.0f));
		vertices.push_back(Mesh::AddVertex(p2, Vector3(1.0f, 0.0f, 0.0f), 0.0f, 0.0f));
		vertices.push_back(Mesh::AddVertex(p3, Vector3(0.0f, 1.0f, 0.0f), 0.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p2, Vector3(0.0f, 1.0f, 0.0f), 1.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p6, Vector3(0.0f, 1.0f, 0.0f), 1.0f, 0.0f));
		vertices.push_back(Mesh::AddVertex(p7, Vector3(0.0f, 1.0f, 0.0f), 0.0f, 0.0f));
		vertices.push_back(Mesh::AddVertex(p4, Vector3(0.0f, -1.0f, 0.0f), 0.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p5, Vector3(0.0f, -1.0f, 0.0f), 1.0f, 1.0f));
		vertices.push_back(Mesh::AddVertex(p1, Vector3(0.0f, -1.0f, 0.0f), 1.0f, 0.0f));
		vertices.push_back(Mesh::AddVertex(p0, Vector3(0.0f, -1.0f, 0.0f), 0.0f, 0.0f));
		std::vector <unsigned int > indices;
		indices.push_back(0); indices.push_back(1); indices.push_back(2);
		indices.push_back(0); indices.push_back(2); indices.push_back(3);
		indices.push_back(4); indices.push_back(5); indices.push_back(6);
		indices.push_back(4); indices.push_back(6); indices.push_back(7);
		indices.push_back(8); indices.push_back(9); indices.push_back(10);
		indices.push_back(8); indices.push_back(10); indices.push_back(11);
		indices.push_back(12); indices.push_back(13); indices.push_back(14);
		indices.push_back(12); indices.push_back(14); indices.push_back(15);
		indices.push_back(16); indices.push_back(17); indices.push_back(18);
		indices.push_back(16); indices.push_back(18); indices.push_back(19);
		indices.push_back(20); indices.push_back(21); indices.push_back(22);
		indices.push_back(20); indices.push_back(22); indices.push_back(23);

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
		mesh.Draw(core);
	}
	
	void CleanUp() {
		mesh.Release();
	}
};