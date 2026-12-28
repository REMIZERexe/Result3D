#include "ChiselApplication.h"

#include "scene/Camera.h"
#include "scene/Material.h"
#include "scene/MeshRenderer.h"
#include "CameraController.h"

void ChiselApplication::onStart()
{
	Entity &camera			  = scene.createEntity(EntityType::Camera);
	camera.transform.position = {0.0f, -1.1f, 0.7f};
	camera.transform.lookAt({0.0f, 0.0f, 0.0f});
	camera.addComponent<CameraController>(input);
	scene.activeCamera = camera.getComponent<Camera>();

	Entity &room			= scene.createEntity(EntityType::StaticProp);
	room.transform.position = {0.0f, 0.0f, 0.0f};
	room.transform.scale	= {0.5f, 0.5f, 0.5f};
	room.getComponent<MeshRenderer>()->mesh = &resources.getMesh("resources/models/viking_room.obj");
	room.addComponent<Material>(resources.getTexture("resources/textures/viking_room.png"));
}

void ChiselApplication::onUpdate(float dt)
{
}