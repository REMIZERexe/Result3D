#pragma once
#include <unordered_map>
#include <memory>
#include "Common.h"
#include "graphics/Texture.h"
#include "graphics/VulkanContext.h"
#include "graphics/Mesh.h"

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