#pragma once
#include "AnimationInstance.h"
#include "GEMLoader.h"
#include "Mesh.h"
#include "Core.h"
#include <vector>
#include <string>
#include "ShaderManager.h"
#include "PSOManager.h"
#include "TextureManager.h"
#include "Camera.h"
#include <unordered_map>
#include "MyMath.h"
#include "BaseMeshObj.h"

class AnimatedMesh : public BaseMeshObj {
public:
	std::vector<Mesh*> meshes;
	AnimationInstance instance;
	TextureManager* textures;
	PSOManager* psos;
	std::string name;
	Shader* shader;
	std::vector<std::string> textureFilenames;
	std::vector<std::string> normalTextureFilenames;
	std::unordered_map<std::string, int> boneNameIndex;

	void LoadMesh(Core* core, const std::string& filename, TextureManager* textures) override {
		GEMLoader::GEMModelLoader loader;
		std::vector <GEMLoader::GEMMesh> gemmeshes;
		GEMLoader::GEMAnimation gemanimation;
		loader.load(filename, gemmeshes, gemanimation);

		for (int i = 0; i < gemmeshes.size(); ++i) {
			Mesh* mesh = new Mesh();
			std::vector<ANIMATED_VERTEX> vertices;
			for (int j = 0; j < gemmeshes[i].verticesAnimated.size(); ++j) {
				ANIMATED_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesAnimated[j], sizeof(ANIMATED_VERTEX));
				vertices.push_back(v);
			}
			textureFilenames.push_back(gemmeshes[i].material.find("albedo").getValue());
			normalTextureFilenames.push_back(gemmeshes[i].material.find("nh").getValue());
			textures->Load(core, textureFilenames.back());
			textures->Load(core, normalTextureFilenames.back());
			mesh->Init(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);
		}

		// load in animation data
		for (int i = 0; i < gemanimation.bones.size(); ++i) {
			Bone bone;
			bone.name = gemanimation.bones[i].name;
			memcpy(&bone.offset, &gemanimation.bones[i].offset, 16 * sizeof(float));
			bone.parentIndex = gemanimation.bones[i].parentIndex;
			instance.animation->skeleton.bones.push_back(bone);
			boneNameIndex[bone.name] = i;
		}

		for (int i = 0; i < gemanimation.animations.size(); ++i) {
			std::string name = gemanimation.animations[i].name;
			AnimationSequence aseq;
			aseq.ticksPerSecond = gemanimation.animations[i].ticksPerSecond;
			for (int n = 0; n < gemanimation.animations[i].frames.size(); ++n)
			{
				AnimationFrame frame;
				for (int index = 0; index < gemanimation.animations[i].frames[n].positions.size(); ++index) {
					Vector3 p;
					Quaternion q;
					Vector3 s;
					memcpy(&p, &gemanimation.animations[i].frames[n].positions[index], sizeof(Vector3));
					frame.positions.push_back(p);
					memcpy(&q, &gemanimation.animations[i].frames[n].rotations[index], sizeof(Quaternion));
					frame.rotations.push_back(q);
					memcpy(&s, &gemanimation.animations[i].frames[n].scales[index], sizeof(Vector3));
					frame.scales.push_back(s);
				}
				aseq.frames.push_back(frame);
			}
			instance.animation->animations.insert({ name, aseq });
		}
		Matrix globalInverse;
		for (int i = 0; i < 16; ++i) {
			globalInverse[i] = gemanimation.globalInverse.m[i];
		}
		instance.animation->skeleton.globalInverse = globalInverse;
	}

	void Create(Core* core, const std::string& filename, ShaderManager* shaderManager,
		PSOManager* psos, TextureManager* textures, const std::string& name) {
		LoadMesh(core, filename, textures);

		shader = shaderManager->Load(core, "./shaders/AnimatedVS.txt", "./shaders/MeshPixelShader.txt");
		this->textures = textures;
		// create pso
		this->psos = psos;
		this->name = name;
		psos->CreatePSO(core, name, shader->vertexShader,
			shader->pixelShader, meshes[0]->inputLayoutDesc);
	}

	void Update(const float& dt, const std::string& animName) {
		instance.Update(animName, dt);
	}

	void Draw(Core* core, const Camera* camera, const Matrix& world) override {
		Matrix view = camera->GetViewMatrix();
		Matrix projection = Matrix::GetProjectionMatrix(camera->fov, camera->aspectRatio, camera->nearPlane, camera->farPlane);
		Matrix VP = projection.Multiply(view);

		for (auto& cb : shader->vsConstantBuffers) {
			// do something
			cb.Update("W", &world);
			cb.Update("VP", &VP);
			cb.Update("bones", instance.matrices);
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
			heapOffset = textures->Find(normalTextureFilenames[i]);
			if (heapOffset >= 0) {
				shader->UpdateTexturePS(core, "normalTex", heapOffset);
			}
			meshes[i]->Draw(core);
		}
	}

	int GetBoneIndex(const std::string& name) const {
		auto it = boneNameIndex.find(name);
		if (it == boneNameIndex.end()) {
			return -1;
		}

		else return it->second;
	}

	/// <summary>
	/// gets the bone's global transform, needs to be used like:
	/// attachmentTransform * boneTransform * attachmentOffset
	/// </summary>
	/// <param name="name">bone name</param>
	/// <returns>the bone's global transform</returns>
	Matrix GetBoneAttachmentMatrix(const std::string& name) const {
		int index = GetBoneIndex(name);
		if (index < 0) {
			return Matrix(1);
		}
		return instance.boneGlobals[index];
	}

	void CleanUp() override {
		for (int i = 0; i < meshes.size(); ++i) {
			meshes[i]->Release();
			delete meshes[i];
		}
		meshes.clear();
	}
};