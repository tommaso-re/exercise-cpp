#include <stdint.h>
#include <iostream>
#include <stdlib.h>
#include <windows.h>

uint8_t camera_size = 10;

enum class terrain : uint8_t
{
	sand = '-',
	water = '~',
	cactus = '#',
	player = '@'
};

uint32_t getPos(uint16_t x, uint16_t y)
{
	return x * 100 + y;
}


struct World
{
	terrain* map = new terrain[(1000 * 1000)];

	World()
	{
		//init sand 0-999
		for (uint16_t x = 0; x <= 999; x++)
		{
			for (uint16_t y = 0; y <= 999; y++)
			{
				map[getPos(x,y)] = terrain::sand;
			}
		}

		//random init water
		for (uint16_t x = 0; x <= 999; x++)
		{
			for (uint16_t y = 0; y <= 999; y++)
			{
				if(std::rand() % 900 == 0)
				{
					map[getPos(x, y)] = terrain::water;
					
				}
			}
		}
	}

	void spawnWater(uint16_t x, uint16_t y, uint16_t probability)
	{
		//i know if it gets outside the world it crash so im not using it for now
		uint16_t new_x = x;
		uint16_t new_y = y;

		map[x * y + y] = terrain::water;
		while (true)
		{

			if (std::rand() % 100 <= probability)
			{
				uint8_t random = std::rand() % 3;

				if (random == 0)
				{
					map[getPos((x + 1), y)] = terrain::water;
					new_x++;
				}
				else if (random == 1)
				{
					map[getPos((x - 1), y)] = terrain::water;
					new_x--;
				}
				else if (random == 2)
				{
					map[getPos(x, (y + 1))] = terrain::water;
					new_y++;
				}
				else if (random == 3)
				{
					map[getPos(x, (y - 1))] = terrain::water;
					new_y--;
				}
				probability--;
			}
			else 
			{
				break;
			}
		}


	}

};

struct Player
{
	uint16_t x = 120;
	uint16_t y = 50;
};

int main()
{
	World world;
	Player player;


	
	std::string buffer = "";

	
	for (short y = player.y + camera_size ; y = player.y - camera_size; y--)
	{
		for (short x = player.x - camera_size; x = player.x + camera_size; x++)
		{
			if (x == player.x && y == player.y)
			{
				buffer.push_back('@');
			}
			else if (world.map[getPos(x, y)] == terrain::sand)
			{
				buffer.push_back('-');
			}
			else if (world.map[getPos(x, y)] == terrain::water)
			{
				buffer.push_back('~');
			}
			else if (world.map[getPos(x, y)] == terrain::cactus)
			{
				buffer.push_back('#');
			}
			

		}
		buffer.push_back('\n');
	}
	

	std::cout << buffer;

	//Sleep(1000);
	//system("cls");

}









//
//constexpr short ceiling = 40;
//constexpr short right_wall = 40;
//
//object world[ceiling][right_wall];
//
//std::string buffer;
//
//
//void fall(short x, short y)
//{
//	if (y == 0)
//	{
//		return;
//	}
//	else if (world[x][y] == object::sand && world[x][y - 1] == object::nothing)
//	{
//		world[x][y] = object::nothing;
//		world[x][y - 1] = object::sand;
//	}
//	else if (world[x][y] == object::sand && world[x + 1][y - 1] == object::nothing && x + 1 != right_wall)
//	{
//		world[x][y] = object::nothing;
//
//		world[x + 1][y - 1] = object::sand;
//	}
//	else if (world[x][y] == object::sand && world[x - 1][y - 1] == object::nothing && x - 1 != -1)
//	{
//		world[x][y] = object::nothing;
//		world[x - 1][y - 1] = object::sand;
//	}
//
//}
//
//int main()
//{
//	//init
//	for (short x = 0; x <= right_wall - 1; x++)
//	{
//		for (short y = 0; y <= ceiling - 1; y++)
//		{
//			world[x][y] = object::nothing;
//		}
//	}
//
//	int a = 0;
//
//	while (true)
//	{
//		buffer = "";
//
//		//spawning
//		if (a % 2 == 0)
//		{
//			world[15][20] = object::sand;
//			world[17][20] = object::sand;
//		}
//
//		a++;
//
//		//updating
//		for (short x = 0; x < right_wall - 1; x++)
//		{
//			for (short y = 0; y < ceiling - 1; y++)
//			{
//				fall(x, y);
//			}
//		}
//
//		//updating frame-buffer
//		for (short y = ceiling - 1; y >= 0; y--)
//		{
//			for (short x = right_wall - 1; x >= 0; x--)
//			{
//				if (world[x][y] == object::nothing)
//				{
//					buffer.push_back(' ');
//				}
//				else
//				{
//					buffer.push_back('#');
//				}
//
//			}
//			buffer.push_back('\n');
//		}
//		//rendering
//		std::cout << buffer;
//
//		Sleep(100);
//		system("cls");
//
//	}
//}
