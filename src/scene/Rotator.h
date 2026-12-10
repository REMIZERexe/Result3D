#pragma once
#include "scene/Entity.h"
#include "scene/Transform.h"

class Rotator : public Component
{
  public:
	Rotator(float degreesPerSecond) : speed(degreesPerSecond) {}

	void update(float dt) override
	{
		owner->transform.angle += glm::radians(speed) * dt;
	}

  private:
	float speed;
};