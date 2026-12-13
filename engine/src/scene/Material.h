#pragma once
#include "graphics/Texture.h"
#include "scene/Component.h"

class Material : public Component
{
  public:
	explicit Material(Texture &tex)
		: texture(&tex)
	{
	}

	Texture *texture; // borrowed, like MeshRenderer's mesh
};