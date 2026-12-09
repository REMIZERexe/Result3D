#pragma once
#include "scene/Entity.h"

class Scene
{
  public:
	Entity &createEntity()
	{
		entities.push_back(std::make_unique<Entity>());
		return *entities.back();
	}

	void update(float dt)
	{
		for (auto &entity : entities)
		    entity->update(dt);
	}

	std::vector<std::unique_ptr<Entity>> entities;
};