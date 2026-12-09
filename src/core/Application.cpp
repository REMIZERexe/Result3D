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
	triangl.addComponent<Transform>().position = {1.3f, 0.0f, 0.0f};
	triangl.addComponent<Rotator>(90.0f);
	triangl.addComponent<MeshRenderer>(resources.getMesh("triangle"));
	renderer.registerMaterial(triangl.addComponent<Material>(resources.getTexture("textures/cat.jpg")));

	Entity &plane = scene.createEntity();
	plane.addComponent<Transform>().position = {-1.3f, 0.0f, 0.0f};
	plane.addComponent<Rotator>(-90.0f);
	plane.addComponent<MeshRenderer>(resources.getMesh("quad"));
	renderer.registerMaterial(plane.addComponent<Material>(resources.getTexture("textures/cat2.png")));

	Entity &room = scene.createEntity();
	room.addComponent<Transform>().position = {0.0f, 0.0f, 0.0f};
	room.getComponent<Transform>()->scale = {0.8f, 0.8f, 0.8f};
	room.addComponent<Rotator>(45.0f);
	room.addComponent<MeshRenderer>(resources.getMesh("models/viking_room.obj"));
	renderer.registerMaterial(room.addComponent<Material>(resources.getTexture("textures/viking_room.png")));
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