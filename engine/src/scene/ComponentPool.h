#pragma once
#include <unordered_map>

#include "Common.h"
#include "Entity.h"
#include "MeshRenderer.h"
#include "scene/Camera.h"

template<typename T>
class ComponentPool
{
  private:
	std::vector<EntityID> owners;
	std::vector<T> components;

	std::unordered_map<EntityID, size_t> indices;

  public:
	template<typename... Args>
	T &emplace(EntityID id, Args &&...args)
	{
		if (indices.contains(id))
		{
			throw std::runtime_error("Component already exists");
		}

		size_t index = components.size();

		owners.push_back(id);
		components.emplace_back(std::forward<Args>(args)...);
		indices.emplace(id, index);

		return components.back();
	}

	T *get(EntityID id)
	{
		auto it = indices.find(id);

		if (it == indices.end())
		{
			return nullptr;
		}

		return &components[it->second];
	}

	void remove(EntityID id)
	{
		auto it = indices.find(id);

		if (it == indices.end())
		{
			return;
		}

		size_t index = it->second;
		size_t last	 = components.size() - 1;

		if (index != last)
		{
			EntityID movedID = owners[last];

			components[index] = std::move(components[last]);
			owners[index]	  = movedID;

			indices[movedID] = index;
		}

		components.pop_back();
		owners.pop_back();
		indices.erase(id);
	}

	size_t size() const
	{
		return components.size();
	}

	T &at(size_t index)
	{
		return components[index];
	}
	EntityID ownerAt(size_t index) const
	{
		return owners[index];
	}
};