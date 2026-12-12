#include "SandboxApplication.h"
#include "Rotator.h"
#include "scene/MeshRenderer.h"
#include "scene/Material.h"
#include "scene/Camera.h"

void SandboxApplication::onStart()
{
    Entity &camera = scene.createEntity("camera");
	camera.transform.position = {0.0f, 2.0f, 1.0f};
	camera.transform.lookAt({0.0f, 0.0f, 0.0f});
	scene.activeCamera = camera.getComponent<Camera>();

	Entity &room = scene.createEntity("prop_static");
	room.transform.scale = {0.8f, 0.8f, 0.8f};
	room.addComponent<Rotator>(glm::vec3(0.0f, 0.0f, 1.0f), 180.0f);
	room.getComponent<MeshRenderer>()->mesh = &resources.getMesh("resources/models/viking_room.obj");
	renderer.registerMaterial(room.addComponent<Material>(resources.getTexture("resources/textures/viking_room.png")));
}