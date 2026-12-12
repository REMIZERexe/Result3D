#pragma once
#include "Common.h"
#include "scene/Entity.h"

class Camera : public Component
{
  public:
	float fov       = 70.0f;   // degrees, vertical
	float nearPlane = 0.1f;
	float farPlane  = 10.0f;

	glm::mat4 viewMatrix() const
	{
		return glm::inverse(owner->transform.matrix());
	}

	glm::mat4 projectionMatrix(float aspect) const
	{
		return glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
	}
};