#include "core/Application.h"

constexpr int WIDTH	 = 1200;
constexpr int HEIGHT = 800;

Application::Application(const char *title)
	: window(WIDTH, HEIGHT, title)
	, context(window)
	, renderer(context, window)
	, resources(context)
	, entityRegistry()
	, scene(entityRegistry)
	, input(window)
{
}

void Application::onStart()
{
}

void Application::onUpdate(float dt)
{
}

void Application::run()
{
	onStart();
	mainLoop();
}

void Application::mainLoop()
{
	auto lastTime = std::chrono::steady_clock::now();

	while (!window.shouldClose())
	{
		window.pollEvents();
		input.update();

		auto now = std::chrono::steady_clock::now();
		float dt = std::chrono::duration<float>(now - lastTime).count();
		lastTime = now;

		onUpdate(dt);
		scene.update(dt);
		renderer.drawFrame(scene);
	}
	context.device.waitIdle();
}