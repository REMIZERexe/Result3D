#pragma once
#include "scene/Camera.h"
#include "scene/Entity.h"
#include "scene/EntityRegistry.h"

class Scene
{
  public:
	Scene(EntityRegistry &registry)
		: entityRegistry(registry)
	{
	}

	CBaseEntity &createEntity(EntityType type)
	{
		auto entity = entityRegistry.createRuntimeEntity(type);

		CBaseEntity &reference = *entity;

		pendingEntities.push_back(std::move(entity));

		return reference;
	}

	EntityRegistry::StaticEntity &createStaticObject(EntityType type)
	{
		auto object = entityRegistry.createStaticEntity(type);

		pendingStaticEntities.push_back(std::move(object));

		return pendingStaticEntities.back();
	}

	void update(float dt)
	{
		for (auto &entity : entities)
		{
			entity->update(dt);
		}

		applyPendingChanges();
	}

	std::vector<std::unique_ptr<CBaseEntity>> entities;
	std::vector<EntityRegistry::StaticEntity> staticEntities;

	CCameraEntity *activeCamera = nullptr;

	void setActiveCamera(CCameraEntity *camera)
	{
		activeCamera = camera;
	}

	CCameraEntity *getActiveCamera() const
	{
		return activeCamera;
	}

  private:
	EntityRegistry &entityRegistry;
	std::vector<std::unique_ptr<CBaseEntity>> pendingEntities;
	std::vector<EntityRegistry::StaticEntity> pendingStaticEntities;

	void applyPendingChanges()
	{
		for (auto &entity : pendingEntities)
		{
			entities.push_back(std::move(entity));
		}
		pendingEntities.clear();

		for (auto &object : pendingStaticEntities)
		{
			staticEntities.push_back(std::move(object));
		}
		pendingStaticEntities.clear();

		if (activeCamera && activeCamera->isPendingDestroy())
		{
			activeCamera = nullptr;
		}

		std::erase_if(entities, [](const auto &entity) { return entity->isPendingDestroy(); });
	}
};