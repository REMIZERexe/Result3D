#pragma once
#include "Common.h"
#include "core/Window.h"

class Input
{
  public:
	explicit Input(Window &window);

	void update();

	bool isKeyDown(int key) const;
	bool isKeyPressed(int key) const;
	bool isKeyReleased(int key) const;

	glm::vec2 getMouseDelta() const;
	void setCursorCaptured(bool captured);

  private:
	Window &window;

	std::array<bool, GLFW_KEY_LAST + 1> currentKeys{};
	std::array<bool, GLFW_KEY_LAST + 1> previousKeys{};

	glm::vec2 mouseLastPos{0.0f, 0.0f};
	glm::vec2 mouseDelta{0.0f, 0.0f};
	bool wasMouseRead = true;
};