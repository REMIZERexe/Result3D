#pragma once
#include "Common.h"
#include "scene/Entity.h"

class Camera : public Component
{
  public:
	float fov		= 100.0f; // degrees, vertical
	float nearPlane = 0.1f;
	float farPlane	= 1000.0f;

	glm::mat4 viewMatrix() const
	{
		return glm::inverse(owner->transform.matrix());
	}

	glm::mat4 projectionMatrix(float aspect) const
	{
		return glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
	}
};