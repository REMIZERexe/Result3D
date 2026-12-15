#include "core/Input.h"

Input::Input(Window &window)
	: window(window)
{
}

bool Input::isKeyDown(int key) const
{
	if (key < 0 || key > GLFW_KEY_LAST)
	{
		return false;
	}

	if (currentKeys[key])
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool Input::isKeyPressed(int key) const
{
	if (key < 0 || key > GLFW_KEY_LAST)
	{
		return false;
	}

	if (currentKeys[key] && !previousKeys[key])
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool Input::isKeyReleased(int key) const
{
	if (key < 0 || key > GLFW_KEY_LAST)
	{
		return false;
	}

	if (!currentKeys[key] && previousKeys[key])
	{
		return true;
	}
	else
	{
		return false;
	}
}

glm::vec2 Input::getMouseDelta() const
{
	return mouseDelta;
}

void Input::setCursorCaptured(bool captured)
{
	glfwSetInputMode(window.handle(), GLFW_CURSOR, captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
	wasMouseRead = true;
}

void Input::update()
{
	double mouseX, mouseY;
	glm::vec2 mousePos;

	previousKeys = currentKeys;

	for (int key = GLFW_KEY_SPACE; key <= GLFW_KEY_LAST; key++)
	{
		currentKeys[key] = glfwGetKey(window.handle(), key) == GLFW_PRESS;
	}

	glfwGetCursorPos(window.handle(), &mouseX, &mouseY);
	mousePos = glm::vec2{static_cast<float>(mouseX), static_cast<float>(mouseY)};

	if (wasMouseRead)
	{
		mouseDelta	 = glm::vec2{0.0f, 0.0f};
		mouseLastPos = mousePos;
		wasMouseRead = false;
	}
	else
	{
		mouseDelta	 = mousePos - mouseLastPos;
		mouseLastPos = mousePos;
	}
}