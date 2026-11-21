#define STB_IMAGE_IMPLEMENTATION
#include "external/stb_image.h"

#include "Image.h"

#include <cstring>
#include <stdexcept>

Image::Image(std::string & path)
{
	int w, h, channels;
	unsigned char* data = stbi_load(path.c_str(), &w, &h, &channels, STBI_rgb_alpha);

	if (!data)
	{
		throw std::runtime_error("Can't load image: " + path);
	}

	width = w;
	height = h;
	pixels.assign(w * h * 4, 0);
	std::memcpy(pixels.data(), data, pixels.size());

	stbi_image_free(data);
}