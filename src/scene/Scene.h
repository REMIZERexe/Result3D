#pragma once
#include "scene/Entity.h"
#include "scene/EntityRegistry.h"

class Camera;

class Scene
{
  public:
	Scene(EntityRegistry& registry)
        : entityRegistry(registry) {}

	Entity &createEntity(const std::string& type)
	{
		auto entity = entityRegistry.create(type);

        Entity& reference = *entity;

        entities.push_back(std::move(entity));

        return reference;
	}

	void update(float dt)
	{
		for (auto &entity : entities)
		    entity->update(dt);
	}

	std::vector<std::unique_ptr<Entity>> entities;

	Camera *activeCamera = nullptr;   // borrowed, like MeshRenderer's mesh

  private:
	EntityRegistry& entityRegistry;
};