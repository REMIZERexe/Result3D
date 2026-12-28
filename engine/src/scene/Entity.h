#pragma once
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

#include "Common.h"
#include "scene/Component.h"
#include "scene/Transform.h"

using EntityID = uint32_t;

class CBaseEntity
{
  public:
	CBaseEntity()						  = default;
	CBaseEntity(const CBaseEntity &)			  = delete;
	CBaseEntity &operator=(const CBaseEntity &) = delete;

	Transform transform;

	void update(float dt);

	void destroy()
	{
		shouldDestroy = true;
	}
	bool isPendingDestroy() const
	{
		return shouldDestroy;
	}

	EntityID getID() const { return id; }

  private:
	std::vector<std::unique_ptr<Component>> components;
	bool shouldDestroy = false;

	EntityID id;
};