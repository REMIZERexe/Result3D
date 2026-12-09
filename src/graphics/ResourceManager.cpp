#include "graphics/ResourceManager.h"

Texture &ResourceManager::getTexture(const std::string &path)
{
	auto it = textures.find(path);   // like dict.get(): an "iterator"
	if (it == textures.end())        // end() means "not found"
	{
        it = textures.emplace(path, std::make_unique<Texture>(context, path)).first;
	}

    return *it->second;
}