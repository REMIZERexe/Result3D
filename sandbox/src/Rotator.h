#pragma once
#include "scene/Entity.h"
#include "scene/Transform.h"

class Rotator : public Component
{
  public:
	Rotator(const glm::vec3 &rotationAxis, float degreesPerSecond)
	    : axis(rotationAxis), speed(degreesPerSecond) {}

	void update(float dt) override
	{
		owner->transform.rotate(axis, glm::radians(speed) * dt);
	}

  private:
	glm::vec3 axis;
	float     speed;
};