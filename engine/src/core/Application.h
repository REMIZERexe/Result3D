#pragma once
#include "Common.h"
#include "core/Window.h"
#include "graphics/VulkanContext.h"
#include "graphics/Renderer.h"
#include "scene/Scene.h"
#include "graphics/ResourceManager.h"

class Application
{
  public:
	explicit Application(const char *title);
	virtual ~Application() = default;
	void run();
	virtual void onStart();
	virtual void onUpdate(float dt);

	Window          window;
	VulkanContext   context;
	
  protected:
	Renderer        renderer;
	ResourceManager resources;
	EntityRegistry  entityRegistry;
	Scene 		    scene;

  private:
	void mainLoop();
};