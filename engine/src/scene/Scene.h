#pragma once
#include "scene/Entity.h"
#include "scene/EntityRegistry.h"
#include "scene/Camera.h"

class Scene
{
  public:
	Scene(EntityRegistry &registry)
		: entityRegistry(registry)
	{
		auto cameraEntity = std::make_unique<Entity>();

		activeCamera = &cameraEntity->addComponent<Camera>();

		entities.push_back(std::move(cameraEntity));
	}

	Entity &createEntity(const std::string &type)
	{
		auto entity = entityRegistry.create(type);

		Entity &reference = *entity;

		pendingEntities.push_back(std::move(entity));

		return reference;
	}

	void update(float dt)
	{
		for (auto &entity : entities)
		{
			entity->update(dt);
		}

		applyPendingChanges();
	}

	std::vector<std::unique_ptr<Entity>> entities;

	Camera *activeCamera = nullptr; // borrowed, like MeshRenderer's mesh

	void setActiveCamera(Camera *camera)
	{
		activeCamera = camera;
	}

	Camera *getActiveCamera() const
	{
		return activeCamera;
	}

  private:
	EntityRegistry &entityRegistry;
	std::vector<std::unique_ptr<Entity>> pendingEntities;

	void applyPendingChanges()
	{
		for (std::unique_ptr<Entity> &entity : pendingEntities)
		{
			entities.push_back(std::move(entity));
		}
		pendingEntities.clear();

		if (activeCamera && (!activeCamera->owner || activeCamera->owner->isPendingDestroy())) //Prevents null access violation
		{
			activeCamera = nullptr;
		}

		std::erase_if(entities, [](const std::unique_ptr<Entity> &entity) { return entity->isPendingDestroy(); });
	}
};