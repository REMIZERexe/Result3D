#include "graphics/ResourceManager.h"
#include "core/Paths.h"

ResourceManager::ResourceManager(VulkanContext &ctx)
	: context(ctx)
{
	meshes.emplace("triangle", std::make_unique<Mesh>(Mesh::createTriangle(context))).first;
	meshes.emplace("quad", std::make_unique<Mesh>(Mesh::createQuad(context))).first;
	meshes.emplace("cube", std::make_unique<Mesh>(Mesh::createCube(context))).first;
}

Texture &ResourceManager::getTexture(const std::string &path)
{
	auto it = textures.find(path);
	if (it == textures.end())
	{
		it = textures.emplace(path, std::make_unique<Texture>(context, assetPath(path))).first;
	}

	return *it->second;
}

Mesh &ResourceManager::getMesh(const std::string &path)
{
	auto it = meshes.find(path);
	if (it == meshes.end())
	{
		it = meshes.emplace(path, std::make_unique<Mesh>(Mesh::loadModel(context, assetPath(path)))).first;
	}

	return *it->second;
}