#include "core/Application.h"
#include "scene/MeshRenderer.h"
#include "scene/Rotator.h"
#include "scene/Transform.h"
#include "scene/Material.h"

constexpr int WIDTH  = 1200;
constexpr int HEIGHT = 800;

Application::Application()
    : window(WIDTH, HEIGHT, "Result3D"), context(window), renderer(context, window),
      quad(Mesh::createQuad(context)), triangle(Mesh::createTriangle(context)),
	  catTexture(context, "textures/cat.jpg"), otherTexture(context, "textures/cat2.png")
{
	Entity &triangl = scene.createEntity();
	triangl.addComponent<Transform>().position = {0.6f, -0.6f, 0.0f};
	triangl.addComponent<Rotator>(90.0f);
	triangl.addComponent<MeshRenderer>(triangle);
	renderer.registerMaterial(triangl.addComponent<Material>(catTexture));

	Entity &plane = scene.createEntity();
	plane.addComponent<Transform>().position = {-0.6f, 0.6f, 0.0f};
	plane.addComponent<Rotator>(-90.0f);
	plane.addComponent<MeshRenderer>(quad);
	renderer.registerMaterial(plane.addComponent<Material>(otherTexture));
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