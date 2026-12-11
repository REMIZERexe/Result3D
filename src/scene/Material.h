#pragma once
#include "graphics/Texture.h"
#include "scene/Component.h"

class Material : public Component
{
  public:
	explicit Material(Texture &tex) : texture(&tex) {}

	Texture          *texture;                  // borrowed, like MeshRenderer's mesh
	vk::DescriptorSet descriptorSet = nullptr;  // filled in by the Renderer
};