#pragma once

#include "core/Window.h"
#include "scene/Component.h"
#include "scene/Entity.h"

class Camera : public Component
{
  public:
	Camera() = default;

	glm::mat4 getViewMatrix();
	glm::mat4 getRotationMatrix();
	glm::mat4 getProjectionMatrix(float aspect);

	float pitch = 0.0f;
	float yaw	= -90.0f;

  private:
	float fov		= 45.0f;
	float nearPlane = 0.1f;
	float farPlane	= 1000.0f;
};