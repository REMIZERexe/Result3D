#pragma once
#include "Common.h"
#include "GlfwGuard.h"

class Window
{
  public:
	Window(int width, int height, const char *title);
	~Window();
	Window(const Window &)            = delete;
	Window &operator=(const Window &) = delete;

	bool        shouldClose() const;
	void        pollEvents() const;
	void        waitEvents() const;
	void        getFramebufferSize(int &width, int &height) const;
	GLFWwindow *handle() const { return window; }

	bool framebufferResized = false;

	GLFWwindow *getWindow(GLFWwindow *window)
	{
		return window;
	}

  private:
	GlfwGuard   glfwGuard;
	GLFWwindow *window = nullptr;
	static void framebufferResizeCallback(GLFWwindow *window, int width, int height);
};