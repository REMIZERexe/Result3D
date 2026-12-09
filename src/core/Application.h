#pragma once
#include "Common.h"
#include "core/Window.h"
#include "graphics/VulkanContext.h"
#include "graphics/Renderer.h"
#include "scene/Scene.h"
#include "graphics/Mesh.h"
#include "graphics/Texture.h"

class Application
{
  public:
	Application();
	void run();

  private:
	Window        window;
	VulkanContext context;
	Renderer      renderer;
	Mesh 		  quad;
	Mesh 		  triangle;
	Texture 	  catTexture;
	Texture 	  otherTexture;
	Scene 		  scene;
	void mainLoop();
};