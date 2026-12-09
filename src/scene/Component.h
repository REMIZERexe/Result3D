#pragma once

class Entity;   // "Entity exists", details are elsewhere

class Component
{
  public:
	virtual ~Component() = default;      // proper cleanup of child classes
	virtual void update(float dt) {}     // children may replace this

	Entity *owner = nullptr;             // the entity I'm attached to
};