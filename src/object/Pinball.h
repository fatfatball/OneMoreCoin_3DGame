#pragma once
#include "BasePhysicalObject.h"
#include "ShaderManager.h"
#include "Core.h"
#include "Window.h"
#include "PSOManager.h"
#include "ShapeSphere.h"
#include "Sphere.h"
#include <string>
#include "Constants.h"

// a standard pinball
class Pinball : public BasePhysicalObject {
public:
	Sphere mesh;
	Core* core;
	float bounceFactor;

	Pinball(Core* core, Window* windowPtr, Scene* scenePtr,
		ShaderManager* shaderManager, PSOManager* psoManager,
		const std::string& name, const Vector4& color) 
		: BasePhysicalObject(windowPtr, scenePtr){
		mesh.Create(core, shaderManager, psoManager, name, color);
		this->core = core;
		mass = 1.0f;
		velocityDamping = 1.f;
		collisionShape = std::make_unique<ShapeSphere>(this, 10);
		transform.scale = { 10,10,10 };
		prevTransform.scale = { 10,10,10 };

		bounceFactor = 0.95f;
	}

	~Pinball() {
		mesh.CleanUp();
	}

	void FixedUpdate(const float& dt) override {
		physicState.force += {0, -GRAVITY_ACCELERATION, 0};
	}

	void Draw(Core* core, const Camera* camera, const Matrix& renderMatrix) override {
		mesh.Draw(core, camera, renderMatrix);
	}

	void OnCollision(BasePhysicalObject* other, const Vector3& normal,
		const Vector3& position, const float& penetration) override {
		//if (other->isTrigger) {
		//	return;
		//}

		//Vector3 v = physicState.velocity;
		//float vn = v.DotProduct(normal);

		//Vector3 reflected = v - normal * ((1.0f + bounceFactor) * vn);

		//transform.position = prevTransform.position + reflected * FIXED_DELTATIME;
	}
};