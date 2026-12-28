#pragma once
#include "scene/Scene.h"
#include "scene/Transform.h"

class Spawner : public Component
{
  public:
	Spawner(Scene &s)
		: scene(s)
	{
	}

	bool spawned = false;

	void update(float dt) override
	{
		if (!spawned)
		{
			for (int i = 0; i <= 1000; i++)
			{
				scene.createEntity(EntityType::StaticProp);
			}
			spawned = true;
		}
	}

  private:
	Scene &scene;
};