#pragma once
#include "scene/Entity.h"
#include "scene/Transform.h"
#include "scene/Camera.h"
#include "core/Input.h"

class CameraController : public Component
{
  public:
	CameraController(Input &input)
		: input(input)
	{
		input.setCursorCaptured(true);
	}

	void processCommands();
	void processMouseMovements(float xOffset, float yOffset);
	void update(float dt) override;

  private:
	Input &input;
	
	glm::vec3 wishedDirection{0.0f};
	glm::vec3 velocity{0.0f};

	bool mouseLock	  = true;
	bool spacePressed = false;

	float movementSpeed	   = 1.0f;
	float mouseSensitivity = 0.1f;
};