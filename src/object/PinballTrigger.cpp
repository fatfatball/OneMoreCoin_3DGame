#include "PinballTrigger.h"
#include "Player.h"
#include "ShapeSphere.h"

PinballTrigger::PinballTrigger(Core* core, Window* windowPtr, Scene* scenePtr, ShaderManager* shaderManager, PSOManager* psoManager, TextureManager* textures)
	: BasePhysicalObject(windowPtr, scenePtr) {
	this->core = core;
	mesh.Create(core, "./Models/TRex.gem", shaderManager, psoManager, textures, "pinballTrigger");
	animController.Create(&mesh);
	animController.AddState(std::make_unique<RunState>(&animController));
	animController.AddState(std::make_unique<IdleState>(&animController));
	animController.SetInitialState("Idle");
	animController.SetBool("isMoving", false);

	auto cylinder = std::make_unique<Cylinder>();
	cylinder->Create(core, shaderManager, psoManager, "cylinder");
	attachment.attachmentOffset.scale = { 0.5f, 0.5f, 0.5f };
	attachment.attachmentOffset.position = { 0,2,0 };
	attachment.Create(std::move(cylinder));
	transform.scale = { 0.12,0.12,0.12 };
	prevTransform.scale = transform.scale;

	collisionShape = std::make_unique<ShapeSphere>(this, 50);

	isEntered = false;
	isStatic = true;
	isTrigger = true;
}

void PinballTrigger::OnCollision(BasePhysicalObject* other, const Vector3& normal, const Vector3& position, const float& penetration) {
	if (auto player = dynamic_cast<Player*>(other)) {
		isEntered = true;
	}
}
