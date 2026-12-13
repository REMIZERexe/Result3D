#pragma once
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

#include "Common.h"
#include "scene/Component.h"
#include "scene/Transform.h"

class Entity
{
  public:
	Entity()						  = default;
	Entity(const Entity &)			  = delete;
	Entity &operator=(const Entity &) = delete;

	Transform transform;

	template<typename T, typename... Args>
	T &addComponent(Args &&...args)
	{
		static_assert(std::is_base_of_v<Component, T>, "T must be a Component");
		auto component	 = std::make_unique<T>(std::forward<Args>(args)...);
		component->owner = this;
		T &reference	 = *component;
		components.push_back(std::move(component));
		return reference;
	}

	template<typename T>
	T *getComponent()
	{
		static_assert(std::is_base_of_v<Component, T>, "T must be a Component");
		for (auto &component : components)
		{
			if (T *found = dynamic_cast<T *>(component.get()))
			{
				return found;
			}
		}
		return nullptr;
	}

	template<typename T>
	const T *getComponent() const
	{
		static_assert(std::is_base_of_v<Component, T>, "T must be a Component");
		for (auto &component : components)
		{
			if (T *found = dynamic_cast<T *>(component.get()))
			{
				return found;
			}
		}
		return nullptr;
	}

	void update(float dt);

	void destroy()
	{
		shouldDestroy = true;
	}
	bool isPendingDestroy() const
	{
		return shouldDestroy;
	}

  private:
	std::vector<std::unique_ptr<Component>> components;
	bool shouldDestroy = false;
};