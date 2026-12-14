#pragma once

#include "core/Window.h"
#include "scene/Component.h"
#include "scene/Entity.h"

class Camera : public Component
{
  public:
	Camera() = default;

	glm::mat4 GetViewMatrix();
	glm::mat4 GetRotationMatrix();
	glm::mat4 GetProjectionMatrix(float aspect);

	glm::vec3 GetPosition() const;

	void ProcessCommands(GLFWwindow *window, float deltaTime);
	void ProcessMouseMovements(float xOffset, float yOffset);
	void update(float deltaTime);

  private:
	glm::vec3 velocity{0.0f};
	glm::vec3 position{0.0f};

	float pitch = 0.0f;
	float yaw	= -90.0f;

	float movementSpeed	   = 5.0f;
	float mouseSensitivity = 0.1f;

	bool mouseLock	  = true;
	bool spacePressed = false;

	float fov		= 45.0f;
	float nearPlane = 0.1f;
	float farPlane	= 1000.0f;
};