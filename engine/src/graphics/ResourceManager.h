#pragma once
#include <memory>
#include <unordered_map>

#include "Common.h"
#include "graphics/Mesh.h"
#include "graphics/Texture.h"
#include "graphics/VulkanContext.h"

class ResourceManager
{
  public:
	ResourceManager(VulkanContext &ctx);

	Texture &getTexture(const std::string &path);
	Mesh &getMesh(const std::string &path);

  private:
	VulkanContext &context;
	std::unordered_map<std::string, std::unique_ptr<Texture>> textures;
	std::unordered_map<std::string, std::unique_ptr<Mesh>> meshes;
};