#pragma once
#include "BaseMeshObj.h"
#include <memory>
#include "MyMath.h"

// the mesh that attaches to another, and controlled by another.
// this is not an object, but another mesh.
class MeshAttachment {
public:
	std::unique_ptr<BaseMeshObj> mesh;
	Transform attachmentOffset;

	void Create(std::unique_ptr<BaseMeshObj>&& obj) {
		mesh = std::move(obj);
	}

	Matrix GetAttachmentMatrix(const Matrix& ownerTransform, const Matrix& boneMatrix) const {
		return ownerTransform * boneMatrix * attachmentOffset.ToMatrix();
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) const {
		mesh->Draw(core, camera, renderMatrix);
	}
};