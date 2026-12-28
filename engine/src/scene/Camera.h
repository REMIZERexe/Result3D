#pragma once

#include "core/Window.h"
#include "scene/Entity.h"

class CCameraEntity : public CBaseEntity
{
  public:
	CCameraEntity() = default;

	glm::mat4 getViewMatrix();
	glm::mat4 getRotationMatrix();
	glm::mat4 getProjectionMatrix(float aspect);
	glm::vec3 getForwardVector();

	float pitch = 0.0f;
	float yaw	= 0.0f;
	float fov	= 100.0f;

  private:
	float nearPlane = 0.05f;
	float farPlane	= 1000.0f;
};