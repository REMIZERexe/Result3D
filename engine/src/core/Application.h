#pragma once
#include "Common.h"
#include "core/Input.h"
#include "core/Window.h"
#include "graphics/Renderer.h"
#include "graphics/ResourceManager.h"
#include "graphics/VulkanContext.h"
#include "scene/Scene.h"

class Application
{
  public:
	explicit Application(const char *title);
	virtual ~Application() = default;
	void run();
	virtual void onStart();
	virtual void onUpdate(float dt);

	Window window;
	VulkanContext context;
	Input input;

  protected:
	Renderer renderer;
	ResourceManager resources;
	EntityRegistry entityRegistry;
	Scene scene;

  private:
	void mainLoop();
};