#pragma once
#include <unordered_map>
#include <functional>
#include <memory>
#include <string>
#include <stdexcept>
#include "Common.h"
#include "Entity.h"
#include "MeshRenderer.h"
#include "scene/Camera.h"

class EntityRegistry
{
  public:
    using EntityFactory = std::function<std::unique_ptr<Entity>()>;

    EntityRegistry()
    {
        registerEntities();
    }

    void registerType(const std::string& name, EntityFactory factory)
    {
        factories[name] = factory;
    }

    std::unique_ptr<Entity> create(const std::string& name)
    {
        auto it = factories.find(name);

        if (it == factories.end())
            throw std::runtime_error("Result3D: Unknown entity type: " + name);

        return it->second();
    }

    void registerEntities()
    {
        registerType("prop_static", []()
        {
            auto entity = std::make_unique<Entity>();

            entity->addComponent<MeshRenderer>();

            return entity;
        });

        registerType("camera", []()
        {
            auto entity = std::make_unique<Entity>();

            entity->addComponent<Camera>();

            return entity;
        });
    }

  private:
    std::unordered_map<std::string, EntityFactory> factories;
};