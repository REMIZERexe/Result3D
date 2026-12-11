#pragma once

class Entity;

class Component
{
  public:
	Component()                             = default;
	virtual ~Component()                    = default;
	Component(const Component &)            = delete;
	Component &operator=(const Component &) = delete;

	virtual void update(float dt) {}

	Entity *owner = nullptr;
};