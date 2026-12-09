#include "graphics/ResourceManager.h"

Texture &ResourceManager::getTexture(const std::string &path)
{
	auto it = textures.find(path);
	if (it == textures.end())
	{
        it = textures.emplace(path, std::make_unique<Texture>(context, path)).first;
	}

    return *it->second;
}