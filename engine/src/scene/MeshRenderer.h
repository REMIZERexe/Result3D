#pragma once
#include "graphics/Mesh.h"
#include "scene/Component.h"

class MeshRenderer : public Component
{
  public:
	MeshRenderer() = default;

	explicit MeshRenderer(Mesh &meshToDraw)
		: mesh(&meshToDraw)
	{
	}

	Mesh *mesh = nullptr;
};