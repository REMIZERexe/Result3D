#pragma once
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <variant>

#include "Common.h"
#include "Entity.h"
#include "MeshRenderer.h"
#include "scene/Camera.h"

enum class EntityType : uint8_t
{
	StaticProp,
	Camera
};

struct StaticProp
{
	Transform transform;
	Mesh *mesh;
};

class EntityRegistry
{
  public:
	using StaticEntity = std::variant<StaticProp>;

	using UnifiedEntity = std::variant<std::unique_ptr<CBaseEntity>, StaticEntity>;

	using RuntimeEntityFactory = std::function<std::unique_ptr<CBaseEntity>()>;
	using StaticEntityFactory  = std::function<StaticEntity()>;

	EntityRegistry()
	{
		registerRuntimeEntities();
		registerStaticEntities();
	}

	void registerType(EntityType type, RuntimeEntityFactory factory)
	{
		runtimeEntityFactories[type] = factory;
	}
	void registerType(EntityType type, StaticEntityFactory factory)
	{
		staticEntityFactories[type] = factory;
	}

	std::unique_ptr<CBaseEntity> createRuntimeEntity(EntityType type)
	{
		if (auto it = runtimeEntityFactories.find(type); it != runtimeEntityFactories.end())
		{
			return it->second();
		}

		throw std::runtime_error("Result3D: Unknown runtime entity type");
	}

	StaticEntity createStaticEntity(EntityType type)
	{
		if (auto it = staticEntityFactories.find(type); it != staticEntityFactories.end())
		{
			return it->second();
		}

		throw std::runtime_error("Result3D: Unknown static entity type");
	}

	void registerRuntimeEntities()
	{
		registerType(EntityType::StaticProp,
					 []()
					 {
						 StaticProp entity;

						 return entity;
					 });

		registerType(EntityType::Camera,
					 []()
					 {
						 auto entity = std::make_unique<CCameraEntity>();

						 return entity;
					 });
	}

	void registerStaticEntities()
	{
		registerType(EntityType::StaticProp, []() { return StaticEntity{StaticProp{}}; });
	}

  private:
	std::unordered_map<EntityType, RuntimeEntityFactory> runtimeEntityFactories;
	std::unordered_map<EntityType, StaticEntityFactory> staticEntityFactories;
};