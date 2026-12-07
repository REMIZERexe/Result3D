#include "core/Window.h"

#include <stb_image.h>

Window::Window(int width, int height, const char *title)
{
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    window = glfwCreateWindow(width, height, title, nullptr, nullptr);

    if (!window)
        throw std::runtime_error("Failed to create GLFW window!");

    // Load window icon
    int iconWidth, iconHeight, channels;

    unsigned char* pixels = stbi_load(
        "resources/Result3D.jpg",
        &iconWidth,
        &iconHeight,
        &channels,
        STBI_rgb_alpha
    );

    GLFWimage image{};
    image.width = iconWidth;
    image.height = iconHeight;
    image.pixels = pixels;

    glfwSetWindowIcon(window, 1, &image);

    stbi_image_free(pixels);

    // Configure window callbacks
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