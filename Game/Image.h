#pragma once

#include <vector>
#include <string>

struct Image
{
	int width=0;
	int height=0;
	std::vector<unsigned char> pixels;

	Image() = default;
	Image(int w, int h) : width(w), height(h), pixels(w* h * 4, 0) {}
	Image(std::string& path);
};