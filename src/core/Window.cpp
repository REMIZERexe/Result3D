#include "core/Window.h"

Window::Window(int width, int height, const char *title)
{
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

	window = glfwCreateWindow(width, height, title, nullptr, nullptr);
	glfwSetWindowUserPointer(window, this);
	glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
}

Window::~Window()
{
	glfwDestroyWindow(window);
}

bool Window::shouldClose() const
{
	return glfwWindowShouldClose(window);
}

void Window::pollEvents() const
{
	glfwPollEvents();
}

void Window::waitEvents() const
{
	glfwWaitEvents();
}

void Window::getFramebufferSize(int &width, int &height) const
{
	glfwGetFramebufferSize(window, &width, &height);
}

void Window::framebufferResizeCallback(GLFWwindow *window, int width, int height)
{
	auto self                = reinterpret_cast<Window *>(glfwGetWindowUserPointer(window));
	self->framebufferResized = true;
}