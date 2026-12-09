#pragma once
#include "Common.h"
#include "core/Window.h"
#include "graphics/VulkanContext.h"
#include "graphics/Renderer.h"
#include "scene/Scene.h"
#include "graphics/Mesh.h"
#include "graphics/ResourceManager.h"

class Application
{
  public:
	Application();
	void run();

  private:
	Window          window;
	VulkanContext   context;
	Renderer        renderer;
	ResourceManager resources;
	Mesh 		    quad;
	Mesh 		    triangle;
	Scene 		    scene;
	void mainLoop();
};