#pragma once
#include "Core.h"
#include "ShaderManager.h"
#include "PSOManager.h"
#include "Mesh.h"
#include <string>
#include "MyMath.h"
#include "Camera.h"
#include "BaseMeshObj.h"

// a simple cylinder, centered at the origin, height 2, radius 1
class Cylinder : public BaseMeshObj {
public:
	Mesh mesh;
	Shader* shader;
	PSOManager* psos;
	std::string name;
	int segments;

	void LoadMesh(Core* core, const std::string& filename, TextureManager* textures) {
		float halfHeight = 1.f;
		float radius = 1.f;
		std::vector<COLORED_VERTEX> vertices;
		std::vector<unsigned int> indices;
		Vector4 color = { 0.7,0.7,0.7,1 };

#pragma region MeshDefine
		for (int i = 0; i <= segments; ++i) {
			float u = (float)i / (float)segments;
			float theta = PI * 2.f * u;
			float c = cosf(theta);
			float s = sinf(theta);
			Vector3 normal = { c, 0.f, s };
			Vector3 tangent = { -s, 0.f, c };

			COLORED_VERTEX bottom = {
				Vector3(radius * c, -halfHeight, radius * s),
				normal,
				color
			};
			vertices.push_back(bottom);

			COLORED_VERTEX top = {
				Vector3(radius * c, halfHeight, radius * s),
				normal,
				color
			};
			vertices.push_back(top);
		}

		for (int i = 0; i < segments; ++i) {
			unsigned int b0 = (unsigned int)(2 * i);
			unsigned int t0 = b0 + 1;
			unsigned int b1 = (unsigned int)(2 * (i + 1));
			unsigned int t1 = b1 + 1;

			indices.push_back(b0);
			indices.push_back(t0);
			indices.push_back(b1);

			indices.push_back(t0);
			indices.push_back(t1);
			indices.push_back(b1);
		}

		unsigned int topCenter = (unsigned int)vertices.size();

		COLORED_VERTEX topCenterVertex = {
			Vector3(0.0f, halfHeight, 0.0f),
			Vector3(0.0f, 1.0f, 0.0f),
			color
		};
		vertices.push_back(topCenterVertex);

		for (int i = 0; i <= segments; ++i) {
			float theta = PI * 2.f * (float)i / (float)segments;
			float c = cosf(theta);
			float s = sinf(theta);

			COLORED_VERTEX v = {
				Vector3(radius * c, halfHeight, radius * s),
				Vector3(0.0f, 1.0f, 0.0f),
				color
			};
			vertices.push_back(v);
		}

		for (int i = 0; i < segments; ++i) {
			unsigned int i0 = topCenter + 1 + i;
			unsigned int i1 = i0 + 1;

			indices.push_back(topCenter);
			indices.push_back(i1);
			indices.push_back(i0);
		}

		unsigned int bottomCenter = (unsigned int)vertices.size();

		COLORED_VERTEX bottomCenterVertex = {
			Vector3(0.0f, -halfHeight, 0.0f),
			Vector3(0.0f, -1.0f, 0.0f),
			color
		};
		vertices.push_back(bottomCenterVertex);

		for (int i = 0; i <= segments; ++i) {
			float theta = PI * 2.f * (float)i / (float)segments;
			float c = cosf(theta);
			float s = sinf(theta);

			COLORED_VERTEX v = {
				Vector3(radius * c, -halfHeight, radius * s),
				Vector3(0.0f, -1.0f, 0.0f),
				color
			};
			vertices.push_back(v);
		}

		for (int i = 0; i < segments; ++i) {
			unsigned int i0 = bottomCenter + 1 + i;
			unsigned int i1 = i0 + 1;

			indices.push_back(bottomCenter);
			indices.push_back(i0);
			indices.push_back(i1);
		}
#pragma endregion
		mesh.Init(core, vertices, indices);
	}

	void Create(Core* core, ShaderManager* shaderManager, PSOManager* psos,
		const std::string& name, const int& segments = 32) {
		this->segments = segments;
		LoadMesh(core, "", nullptr);
		this->name = name;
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