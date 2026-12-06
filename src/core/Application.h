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
	Window        window;      // 1st: created first, destroyed last
	VulkanContext context;     // 2nd
	Renderer      renderer;    // 3rd: destroyed first
	void mainLoop();
};