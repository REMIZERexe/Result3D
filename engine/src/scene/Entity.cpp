#include "scene/Entity.h"

void Entity::update(float dt)
{
	for (auto &component : components)
	{
		component->update(dt);
	}
}