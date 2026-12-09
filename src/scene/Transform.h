#pragma once
#include "Common.h"
#include "scene/Component.h"

class Transform : public Component
{
  public:
	glm::vec3 position{0.0f, 0.0f, 0.0f};
	float     angle = 0.0f;   // radians, around Z
	glm::vec3 scale{1.0f, 1.0f, 1.0f};

	glm::mat4 matrix() const   // const = "this doesn't change the object"
	{
		glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
		m           = glm::rotate(m, angle, glm::vec3(0.0f, 0.0f, 1.0f));
		return glm::scale(m, scale);
	}
};