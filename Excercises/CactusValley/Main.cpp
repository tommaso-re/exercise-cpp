#include <stdint.h>
#include <iostream>
#include <stdlib.h>
#include <windows.h>

uint16_t world_size = 10000;
uint8_t camera_size_x = 80;
uint8_t camera_size_y = 25;



//im aware that if the player exit the world it crashes
enum class terrain : uint8_t
{
	sand = '-',
	water = '~',
	cactus = '#',
	player = '@'
};

uint32_t getPos(uint16_t x, uint16_t y)
{
	return x * world_size + y;
}


struct Player
{
	uint16_t x = 5000;
	uint16_t y = 5000;
	float f_x = 5000;
	float f_y = 5000;

	void move()
	{
		if (GetAsyncKeyState('W') & 0x8000)
		{
			f_y += 0.1;
		}
		if (GetAsyncKeyState('S') & 0x8000)
		{
			f_y -= 0.1;
		}
		if (GetAsyncKeyState('A') & 0x8000)
		{
			f_x -= 0.1;
		}
		if (GetAsyncKeyState('D') & 0x8000)
		{
			f_x += 0.1;
		}
		x = (uint16_t)f_x;
		y = (uint16_t)f_y;
	}

	void update()
	{
		move();
	}
};

struct World
{
	terrain* map = new terrain[(world_size * world_size)];
	Player player;

	World()
	{
		//init sand 0-999
		for (uint16_t x = 0; x <= world_size - 1; x++)
		{
			for (uint16_t y = 0; y <= world_size - 1; y++)
			{
				map[getPos(x,y)] = terrain::sand;
			}
		}

		//random init water
		for (uint16_t x = 0; x <= world_size - 1; x++)
		{
			for (uint16_t y = 0; y <= world_size - 1; y++)
			{
				if(std::rand() % 10000 == 0)
				{
					spawnWater(x, y, (uint16_t)((rand() % 200) + 10));
				}
			}
		}

		//random init cactus
		for (uint16_t x = 0; x <= world_size - 1; x++)
		{
			for (uint16_t y = 0; y <= world_size - 1; y++)
			{
				if(std::rand() % 500 == 0)
				{
					if (map[getPos(x, y)] != terrain::water)
					{
						map[getPos(x, y)] = terrain::cactus;
					}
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

				if (random == 1)
				{
					if (new_x + 1 <= world_size - 1)

					{
						map[getPos((new_x + 1), new_y)] = terrain::water;
						new_x++;
					}
				}
				else if (random == 3)
				{
					if (new_x - 1 >= 0)
					{
						map[getPos((new_x - 1), new_y)] = terrain::water;
						new_x--;
					}
				}
				else if (random == 2)
				{
					if (new_y + 1 <= world_size - 1)
					{
						map[getPos(new_x, (new_y + 1))] = terrain::water;
						new_y++;
					}
				}
				else if (random == 0)
				{
					if (new_y - 1 >= 0)
					{
						map[getPos(new_x, (new_y - 1))] = terrain::water;
						new_y--;
					}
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



int main()
{
	World world;
	

	while (true)
	{
		//input handling
		world.player.update();


		std::string buffer = "";

		//rendering
		for (short y = world.player.y + camera_size_y; y >= world.player.y - camera_size_y; y--)
		{
			for (short x = world.player.x - camera_size_x; x <= world.player.x + camera_size_x; x++)
			{
				if (x == world.player.x && y == world.player.y)
				{
					
					buffer.append("\033[37m@");
				}
				else if (world.map[getPos(x, y)] == terrain::sand)
				{
					buffer.append("\033[33m`");
				}
				else if (world.map[getPos(x, y)] == terrain::water)
				{
					buffer.append("\033[34m~");
				}
				else if (world.map[getPos(x, y)] == terrain::cactus)
				{
					buffer.append("\033[32m*");
				}


			}
			buffer.push_back('\n');
		}

		system("cls");
		std::cout << buffer;

		Sleep(16.7);
		
	}
}



