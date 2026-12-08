#pragma once
#include "Core.h"
#include "ShaderManager.h"
#include "PSOManager.h"
#include "Mesh.h"
#include <string>
#include "MyMath.h"
#include "Camera.h"

// base class for all mesh objects, such as cube, sphere...
class BaseMeshObj {
public:
	virtual void Draw(Core* core, const Camera* camera, const Matrix& world) = 0;
	virtual void CleanUp() = 0;
};