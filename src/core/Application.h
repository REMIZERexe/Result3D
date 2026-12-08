#pragma once
#include "Common.h"
#include "core/Window.h"
#include "graphics/VulkanContext.h"
#include "graphics/Renderer.h"

class Application
{
  public:
	Application();
	void run();

  private:
	Window        window;
	VulkanContext context;
	Renderer      renderer;
	void mainLoop();
};