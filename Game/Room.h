#pragma once

#include <iostream>
#include <vector>

#include "Tile.h"

class Room
{
private:
	int m_width;
	int m_height;
	Tile m_enterDoor;
	std::vector<std::vector<Tile>> m_room;
	std::vector<Tile> m_exitDoors;
public:
	Room() : m_width(0), m_height(0), m_enterDoor(Tile()), m_room(std::vector<std::vector<Tile>>()), m_exitDoors(std::vector<Tile>()) {}
	Room(int width, int height, Tile& enterDoor, std::vector<Tile>& exitDoors);
	void PrintRoom();
};