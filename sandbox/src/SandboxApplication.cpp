#include "SandboxApplication.h"

#include "Rotator.h"
#include "SelfDestruct.h"
#include "Spawner.h"
#include "scene/Camera.h"
#include "scene/Material.h"
#include "scene/MeshRenderer.h"
#include "CameraController.h"

void SandboxApplication::onStart()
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

void SandboxApplication::onUpdate(float dt)
{
	if (input.isKeyPressed(GLFW_KEY_E)) // You can spawn an object by pressing E!
	{
		Entity &room			= scene.createEntity(EntityType::StaticProp);
		room.transform.position = {0.0f, 0.0f, 0.0f};
		room.transform.scale	= {1.0f, 1.0f, 1.0f};
		room.addComponent<Rotator>(glm::vec3(0.0f, 0.0f, 1.0f), 45.0f);
		room.getComponent<MeshRenderer>()->mesh = &resources.getMesh("resources/models/viking_room.obj");
		room.addComponent<Material>(resources.getTexture("resources/textures/viking_room.png"));
	}
	else if (input.isKeyPressed(GLFW_KEY_ESCAPE))
	{
		glfwSetWindowShouldClose(window.handle(), GLFW_TRUE);
	}
}