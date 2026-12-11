#pragma once
#include "graphics/Mesh.h"
#include "scene/Component.h"

class MeshRenderer : public Component
{
  public:
	explicit MeshRenderer(Mesh &meshToDraw) : mesh(&meshToDraw) {}

	Mesh *mesh;   // borrowed, not owned
};