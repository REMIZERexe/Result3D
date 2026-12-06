#pragma once
#include "Common.h"
#include "GlfwGuard.h"      // must come after Common.h

class Window
{
  public:
	Window(int width, int height, const char *title);
	~Window();
	Window(const Window &)            = delete;   // GLFW stores 'this', so no copying
	Window &operator=(const Window &) = delete;

	bool        shouldClose() const;
	void        pollEvents() const;
	void        waitEvents() const;
	void        getFramebufferSize(int &width, int &height) const;
	GLFWwindow *handle() const { return window; }

	bool framebufferResized = false;

  private:
	GlfwGuard   glfwGuard;          // keep FIRST so GLFW outlives the window
	GLFWwindow *window = nullptr;
	static void framebufferResizeCallback(GLFWwindow *window, int width, int height);
};