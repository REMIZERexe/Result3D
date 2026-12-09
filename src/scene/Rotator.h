#pragma once
#include "scene/Entity.h"
#include "scene/Transform.h"

class Rotator : public Component
{
  public:
	Rotator(float radiansPerSecond) : speed(radiansPerSecond) {}

	void update(float dt) override
	{
		Transform *transform = owner->getComponent<Transform>();
		if (transform)   // false if there's no Transform
		{
			transform->angle += glm::radians(speed) * dt;
		}
	}

  private:
	float speed;
};