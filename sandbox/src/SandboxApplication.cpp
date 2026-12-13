#include "SandboxApplication.h"

#include "Rotator.h"
#include "Spawner.h"
#include "SelfDestruct.h"
#include "scene/Camera.h"
#include "scene/Material.h"
#include "scene/MeshRenderer.h"

void SandboxApplication::onStart()
{
	Entity &camera			  = scene.createEntity("camera");
	camera.transform.position = {0.0f, 15.0f, 10.0f};
	camera.transform.lookAt({0.0f, 0.0f, 0.0f});
	scene.activeCamera = camera.getComponent<Camera>();

	for (float i = -15.0f; i <= 15.0f; i++)
	{
		for (float j = -15.0f; j <= 15.0f; j++)
		{
			Entity &room			= scene.createEntity("prop_static");
			room.transform.position = {i, j, 0.0f};
			room.transform.scale	= {0.8f, 0.8f, 0.8f};
			room.addComponent<Rotator>(glm::vec3(0.0f, 0.0f, 1.0f), 45.0f);
			room.addComponent<SelfDestruct>(5.0f);
			room.getComponent<MeshRenderer>()->mesh = &resources.getMesh("resources/models/viking_room.obj");
			room.addComponent<Material>(resources.getTexture("resources/textures/viking_room.png"));
		}
	}
}