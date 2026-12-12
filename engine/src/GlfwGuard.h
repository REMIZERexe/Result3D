#pragma once

#include <GLFW/glfw3.h>

#include <stdexcept>

struct GlfwGuard
{
	GlfwGuard()
	{
		if (!glfwInit())
		{
			throw std::runtime_error("GLFW: Failed to initialize GLFW!");
		}
	}

	~GlfwGuard()
	{
		glfwTerminate();
	}
};