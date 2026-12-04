#pragma once
#include "Core.h"
#include "ShaderManager.h"
#include "PSOManager.h"
#include "Mesh.h"
#include <string>
#include "MyMath.h"

// only for test
class Sphere {
public:
	Mesh mesh;
	Shader* shader;
	PSOManager* psos;
	std::string name;
	float time;

	void Create(Core* core, ShaderManager* shaderManager, PSOManager* psos) {
		int rings = 64;
		int segments = 64;
		float radius = 2.f;
		std::vector<STATIC_VERTEX> vertices;
		std::vector <unsigned int > indices;

		for (int lat = 0; lat <= rings; lat++) {
			float theta = lat * PI / rings;
			float sinTheta = sinf(theta);
			float cosTheta = cosf(theta);
			for (int lon = 0; lon <= segments; lon++) {
				float phi = lon * 2.0f * PI / segments;
				float sinPhi = sinf(phi);
				float cosPhi = cosf(phi);
				Vector3 position(radius * sinTheta * cosPhi, radius * cosTheta,
					radius * sinTheta * sinPhi);
				Vector3 normal = position.Normalize();
				float tu = 1.0f - (float)lon / segments;
				float tv = 1.0f - (float)lat / rings;
				vertices.push_back(Mesh::AddVertex(position, normal, tu, tv));
			}
		}
		for (int lat = 0; lat < rings; lat++) {
			for (int lon = 0; lon < segments; lon++) {
				int current = lat * (segments + 1) + lon;
				int next = current + segments + 1;
				indices.push_back(current);
				indices.push_back(next);
				indices.push_back(current + 1);
				indices.push_back(current + 1);
				indices.push_back(next);
				indices.push_back(next + 1);
			}
		}

		name = "Sphere";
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
		world[3] = 3;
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