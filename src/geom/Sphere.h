#pragma once
#include "Core.h"
#include "ShaderManager.h"
#include "PSOManager.h"
#include "Mesh.h"
#include <string>
#include "MyMath.h"
#include "Camera.h"
#include "BaseMeshObj.h"

// a simple sphere, centered at the origin, radius 1
class Sphere : public BaseMeshObj {
public:
	Mesh mesh;
	Shader* shader;
	PSOManager* psos;
	std::string name;
	Vector4 color;

	void LoadMesh(Core* core, const std::string& filename, TextureManager* textures) override {
		int rings = 32;
		int segments = 32;
		float radius = 1.f;
		std::vector<COLORED_VERTEX> vertices;
		std::vector<unsigned int> indices;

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
				//float tu = 1.0f - (float)lon / segments;
				//float tv = 1.0f - (float)lat / rings;
				vertices.push_back({ position, normal, color });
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
		mesh.Init(core, vertices, indices);
	}

	void LoadMeshOld(Core* core) {
		int rings = 32;
		int segments = 32;
		float radius = 1.f;
		std::vector<STATIC_VERTEX> vertices;
		std::vector<unsigned int> indices;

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
		mesh.Init(core, vertices, indices);
	}

	void Create(Core* core, ShaderManager* shaderManager, PSOManager* psos,
		const std::string& name, const Vector4& color) {
		this->name = name;
		this->color = color;
		LoadMesh(core, "", nullptr);
		shader = shaderManager->Load(core, "./shaders/ColoredVS.txt", "./shaders/ColoredPS.txt");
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