#include "core/Application.h"
#include "scene/MeshRenderer.h"
#include "scene/Rotator.h"
#include "scene/Transform.h"
#include "scene/Material.h"

constexpr int WIDTH  = 1200;
constexpr int HEIGHT = 800;

Application::Application()
    : window(WIDTH, HEIGHT, "Result3D"), context(window), renderer(context, window),
      resources(context)
{
	Entity &triangl = scene.createEntity();
	triangl.transform.position = {1.3f, 0.0f, 0.0f};
	triangl.addComponent<Rotator>(glm::vec3(1.0f, 1.0f, 1.0f), 90.0f);
	triangl.addComponent<MeshRenderer>(resources.getMesh("triangle"));
	renderer.registerMaterial(triangl.addComponent<Material>(resources.getTexture("../resources/textures/cat.jpg")));

	Entity &cube = scene.createEntity();
	cube.transform.position = {-1.3f, 0.0f, 0.0f};
	cube.addComponent<Rotator>(glm::vec3(0.0f, 0.0f, 1.0f), -90.0f);
	cube.addComponent<MeshRenderer>(resources.getMesh("cube"));
	renderer.registerMaterial(cube.addComponent<Material>(resources.getTexture("../resources/textures/cat2.png")));
	Entity &cube2 = scene.createEntity();
	cube2.transform.position = {-1.3f, 0.0f, 0.75f};
	cube2.transform.scale = {0.5f, 0.5f, 0.5f};
	cube2.addComponent<Rotator>(glm::vec3(0.0f, 0.0f, 1.0f), -90.0f);
	cube2.addComponent<MeshRenderer>(resources.getMesh("cube"));
	renderer.registerMaterial(cube2.addComponent<Material>(resources.getTexture("../resources/textures/cat2.png")));

	Entity &room = scene.createEntity();
	room.transform.scale = {0.8f, 0.8f, 0.8f};
	room.addComponent<Rotator>(glm::vec3(0.0f, 0.0f, 1.0f), 45.0f);
	room.addComponent<MeshRenderer>(resources.getMesh("../resources/models/viking_room.obj"));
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