#pragma once
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>
#include "Common.h"
#include "scene/Component.h"

class Entity
{
  public:
	Entity() = default;
	Entity(const Entity &)            = delete;   // no copies: components point to THIS one
	Entity &operator=(const Entity &) = delete;

	template <typename T, typename... Args>
	T &addComponent(Args &&...args)
	{
		static_assert(std::is_base_of_v<Component, T>, "T must be a Component");
		auto component = std::make_unique<T>(std::forward<Args>(args)...);   // create it
		component->owner = this;
		T &reference = *component;                      // remember where it is
		components.push_back(std::move(component));     // the list now owns it
		return reference;
	}

	template <typename T>
	T *getComponent()
	{
		for (auto &component : components)
		{
			if (T *found = dynamic_cast<T *>(component.get()))   // "is it a T?"
				return found;
		}
		return nullptr;
	}

	void update(float dt);

  private:
	std::vector<std::unique_ptr<Component>> components;
};