#include "core/Application.h"

constexpr int WIDTH  = 1200;
constexpr int HEIGHT = 800;

Application::Application()
    : window(WIDTH, HEIGHT, "Result3D"), context(window), renderer(context, window) {}

void Application::run() { mainLoop(); }

void Application::mainLoop()
{
	while (!window.shouldClose())
	{
		window.pollEvents();
		renderer.drawFrame();
	}
	context.device.waitIdle();
}