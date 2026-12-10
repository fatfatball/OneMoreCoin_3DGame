#pragma once
#include "MyMath.h"
#include "Vertex.h"
#include <vector>
#include "Core.h"
#include "ShaderManager.h"
#include "PSOManager.h"
#include "Mesh.h"
#include "Camera.h"
#include "BaseMeshObj.h"

// a simple cube, centered at the origin, edge length 2
class Cube : BaseMeshObj {
public:
	Mesh mesh;
	Shader* shader;
	PSOManager* psos;
	std::string name;

	void LoadMesh(Core* core, const std::string& filename, TextureManager* textures) override {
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
	}

	void Create(Core* core, ShaderManager* shaderManager, PSOManager* psos, const std::string& name) {
		LoadMesh(core, "", nullptr);
		
		this->name = name;
		shader = shaderManager->Load(core, "./shaders/VertexShader.txt", "./shaders/PixelShader.txt");
		this->psos = psos;
		psos->CreatePSO(core, name, shader->vertexShader,
			shader->pixelShader, mesh.inputLayoutDesc);
	}

	void Draw(Core* core, const Camera* camera, const Matrix& world) override {
		Matrix view = camera->GetViewMatrix();
		Matrix projection = Matrix::GetProjectionMatrix(camera->fov, camera->aspectRatio, camera->nearPlane, camera->farPlane);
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
	
	void CleanUp() override {
		mesh.Release();
	}
};