#include "TileLibrary.h"

#include <filesystem>
#include <string>

TileLibrary::TileLibrary()
{
	std::filesystem::path root("resources/tiles");

	for (const auto& folder : std::filesystem::directory_iterator(root))
	{
		std::string folderName = folder.path().filename().string();

		for (const auto& file : std::filesystem::directory_iterator(folder.path()))
		{
			std::string fileName = file.path().stem().string();
			std::string filePath = file.path().string();
			Image image(filePath);
			
			m_tiles[folderName][fileName] = std::move(image);
		}
	}
}

void TileLibrary::blit(const Image& source, Image& destination, int x, int y)
{
	if (x < 0 || y < 0 || x + source.width > destination.width || y + source.height > destination.height)
	{
		throw std::runtime_error("Image blit out of bounds!");
	}

	for (size_t row = 0; row < source.height; ++row)
	{
		size_t sourceOffset = row * source.width * 4;
		size_t destinationOffset = ((y + row) * destination.width + x) * 4;

		std::memcpy(destination.pixels.data() + destinationOffset, source.pixels.data() + sourceOffset, source.width * 4);
	}
}