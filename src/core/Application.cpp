#include "core/Application.h"
#include "scene/MeshRenderer.h"
#include "scene/Rotator.h"
#include "scene/Transform.h"
#include "scene/Material.h"
#include "scene/Camera.h"

constexpr int WIDTH  = 1200;
constexpr int HEIGHT = 800;

Application::Application()
    : window(WIDTH, HEIGHT, "Result3D"), context(window), renderer(context, window),
      resources(context), entityRegistry(), scene(entityRegistry)
{
	Entity &camera = scene.createEntity("camera");
	camera.transform.position = {0.0f, 2.0f, 1.0f};
	camera.transform.lookAt({0.0f, 0.0f, 0.0f});
	scene.activeCamera = camera.getComponent<Camera>();

	Entity &room = scene.createEntity("prop_static");
	room.transform.scale = {0.8f, 0.8f, 0.8f};
	room.addComponent<Rotator>(glm::vec3(0.0f, 0.0f, 1.0f), 45.0f);
	room.getComponent<MeshRenderer>()->mesh = &resources.getMesh("../resources/models/viking_room.obj");
	renderer.registerMaterial(room.addComponent<Material>(resources.getTexture("../resources/textures/viking_room.png")));
}

void Application::run() { mainLoop(); }

void Application::mainLoop()
{
	auto lastTime = std::chrono::steady_clock::now();

	while (!window.shouldClose())
	{
		window.pollEvents();

		auto  now = std::chrono::steady_clock::now();
		float dt  = std::chrono::duration<float>(now - lastTime).count();
		lastTime  = now;

		scene.update(dt);
		renderer.drawFrame(scene);
	}
	context.device.waitIdle();
}