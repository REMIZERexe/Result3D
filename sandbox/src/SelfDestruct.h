#pragma once
#include "scene/Scene.h"
#include "scene/Transform.h"

class SelfDestruct : public Component
{
  public:
	SelfDestruct(float lt)
		: lifetime(lt)
	{
	}

	void update(float dt) override
	{
		lifetime -= dt;
		if (lifetime <= 0.0f)
		{
			owner->destroy();
		}
	}

  private:
	float lifetime;
};