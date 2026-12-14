#pragma once
#include "BaseMeshObj.h"
#include "Vertex.h"
#include "StaticMesh.h"
#include <memory>
#include <vector>

struct INSTANCE {
	Matrix w;
};

class InstancingStaticMesh : public BaseMeshObj {
public:
	std::unique_ptr<StaticMesh> mesh;
	ID3D12Resource* instanceBuffer;
	D3D12_VERTEX_BUFFER_VIEW instanceView;

	int numInstances = 0;
	int maxInstances;
	INSTANCE* instances;

	void LoadMesh(Core* core, const std::string& filename, TextureManager* textures) override {
		mesh = std::make_unique<StaticMesh>();
		mesh->LoadMesh(core, filename, textures);
	}

	void Create(Core* core, const std::string& filename, ShaderManager* shaderManager,
		PSOManager* psos, TextureManager* textures, const std::string& name, const int& maxNum = 128){
		std::string VSPath = "./shaders/InstancingStaticVs.txt";
		std::string PSPath = "./shaders/MeshPixelShader.txt";
		Create(core, filename, shaderManager, psos, textures, name, VSPath, PSPath, maxNum);
	}

	void Create(Core* core, const std::string& filename, ShaderManager* shaderManager,
		PSOManager* psos, TextureManager* textures, const std::string& name, 
		const std::string& VSPath, const std::string& PSPath, const int& maxNum = 128) {
		LoadMesh(core, filename, textures);

		mesh->psos = psos;
		mesh->name = name;
		mesh->textures = textures;
		mesh->shader = shaderManager->Load(core, VSPath, PSPath);
		psos->CreatePSO(core, name, mesh->shader->vertexShader,
			mesh->shader->pixelShader, VertexLayoutCache::GetInstancingStaticLayout());

		maxInstances = maxNum;
		int matrixSizeInBytes = sizeof(INSTANCE);

		D3D12_HEAP_PROPERTIES heapProps = {};
		heapProps.Type = D3D12_HEAP_TYPE_UPLOAD;
		heapProps.CreationNodeMask = 1;
		heapProps.VisibleNodeMask = 1;
		D3D12_RESOURCE_DESC desc = {};
		desc.Width = maxInstances * matrixSizeInBytes;
		desc.Height = 1;
		desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		desc.DepthOrArraySize = 1;
		desc.MipLevels = 1;
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		HRESULT hr = core->device->CreateCommittedResource(&heapProps, D3D12_HEAP_FLAG_NONE, &desc,
			D3D12_RESOURCE_STATE_GENERIC_READ, NULL, IID_PPV_ARGS(&instanceBuffer));
		if (FAILED(hr)) {
			MessageBoxA(NULL, "instance buffer create failed", "instance buffer", 0);
		}

		hr = instanceBuffer->Map(0, nullptr, (void**)&instances);
		if (FAILED(hr)) {
			MessageBoxA(NULL, "instance buffer mapping failed", "instance buffer", 0);
		}

		instanceView.BufferLocation = instanceBuffer->GetGPUVirtualAddress();
		instanceView.StrideInBytes = matrixSizeInBytes;
		instanceView.SizeInBytes = numInstances * matrixSizeInBytes;
	}

	void SetInstances(Core* core, const std::vector<INSTANCE>& worlds) {
		numInstances = min(worlds.size(), maxInstances);
		int matrixSizeInBytes = sizeof(INSTANCE);

		if (numInstances > 0) {
			memcpy(instances, worlds.data(), numInstances * matrixSizeInBytes);
		}

		instanceView.SizeInBytes = numInstances * matrixSizeInBytes;
	}

	void Draw(Core* core, const Camera* camera, const Matrix& world) override {
		Matrix view = camera->GetViewMatrix();
		Matrix projection = Matrix::GetProjectionMatrix(camera->fov, camera->aspectRatio, camera->nearPlane, camera->farPlane);
		Matrix VP = projection.Multiply(view);
		for (auto& cb : mesh->shader->vsConstantBuffers) {
			// do something
			cb.Update("W", &world);
			cb.Update("VP", &VP);
		}
		for (auto& cb : mesh->shader->psConstantBuffers) {
			// do something
		}
		mesh->shader->Apply(core);
		mesh->psos->Bind(core, mesh->name);

		D3D12_VERTEX_BUFFER_VIEW bufferViews[2];
		for (int i = 0; i < mesh->meshes.size(); ++i) {
			int heapOffset = mesh->textures->Find(mesh->textureFilenames[i]);
			if (heapOffset >= 0) {
				mesh->shader->UpdateTexturePS(core, "tex", heapOffset);
			}
			heapOffset = mesh->textures->Find(mesh->normalTextureFilenames[i]);
			if (heapOffset >= 0) {
				mesh->shader->UpdateTexturePS(core, "normalTex", heapOffset);
			}
			bufferViews[0] = mesh->meshes[i]->vbView;
			bufferViews[1] = instanceView;
			core->GetCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
			core->GetCommandList()->IASetVertexBuffers(0, 2, bufferViews);
			core->GetCommandList()->IASetIndexBuffer(&mesh->meshes[i]->ibView);
			core->GetCommandList()->DrawIndexedInstanced(mesh->meshes[i]->numMeshIndices, numInstances, 0, 0, 0);
		}
	}

	void CleanUp() override {
		if (mesh) {
			mesh->CleanUp();
		}
		if (instanceBuffer) {
			instanceBuffer->Unmap(0, nullptr);
			instanceBuffer->Release();
		}
	}
};