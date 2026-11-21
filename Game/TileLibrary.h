#pragma once

#include <unordered_map>
#include <string>

#include "Image.h"

class TileLibrary
{
private:
	std::unordered_map<std::string, std::unordered_map<std::string, Image>> m_tiles;

public:
	TileLibrary();
	void blit(const Image& source, Image& destination, int x, int y);

	const Image& getTile(const std::string& folder, const std::string& name) const
	{
		return m_tiles.at(folder).at(name);
	}

	std::unordered_map<std::string, Image>& operator[](const std::string key)
	{
		return m_tiles[key];
	}
};