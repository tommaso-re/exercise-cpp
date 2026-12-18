#include <stdint.h>
#include <iostream>
#include <stdlib.h>
#include <windows.h>

#include "Common.h"
#include "Mystd.h"

/*

		CACTUS VALLEY

		bug currently discovered but no need to fix them:
		-1 if player exit the world it crashes


*/
//


class Entity
{
public:
	terrain* map = nullptr;
	uint16_t x = 5000;
	uint16_t y = 5000;
	float f_x = 5000;
	float f_y = 5000;
	float x_speed = 0.1;
	float y_speed = 0.15;

	Entity(terrain* Map, uint16_t X_position, uint16_t Y_position, float X_speed, float Y_speed)
		:map(Map), x(X_position), y(Y_position), f_x(X_position), f_y(Y_position), x_speed(X_speed), y_speed(Y_speed) {}

	void move(direction dir)
	{
		if (dir == direction::up && map[getPos(x, y + 1)] != terrain::cactus && map[getPos(x, y + 1)] != terrain::water)
		{
			f_y += y_speed;
		}

		if (dir == direction::down && map[getPos(x, y - 1)] != terrain::cactus && map[getPos(x, y - 1)] != terrain::water)
		{
			f_y -= y_speed;
		}

		if (dir == direction::left && map[getPos(x - 1, y)] != terrain::cactus && map[getPos(x - 1, y)] != terrain::water)
		{
			f_x -= x_speed;
		}

		if (dir == direction::right && map[getPos(x + 1, y)] != terrain::cactus && map[getPos(x + 1, y)] != terrain::water)
		{
			f_x += x_speed;
		}
		

		
		x = (uint16_t)f_x;
		y = (uint16_t)f_y;
	}

	virtual void movementBrain() = 0;
	
	virtual void update() = 0;
	
};

class  Player : public Entity
{
public:

	Player(terrain* Map, uint16_t X_position, uint16_t Y_position, float X_speed, float Y_speed)
		:Entity(Map, X_position, Y_position, X_speed, Y_speed) {}
	
	void movementBrain()
	{
		if (GetAsyncKeyState('W') & 0x8000)
		{
			move(direction::up);
		}
		if (GetAsyncKeyState('A') & 0x8000)
		{
			move(direction::left);
		}
		if (GetAsyncKeyState('S') & 0x8000)
		{
			move(direction::down);
		}
		if (GetAsyncKeyState('D') & 0x8000)
		{
			move(direction::right);
		}
	}

	void update()
	{
		movementBrain();
	}
	
};

class  Zombie : public Entity
{
public:

	Zombie(terrain* Map, uint16_t X_position, uint16_t Y_position, float X_speed, float Y_speed)
		:Entity(Map, X_position, Y_position, X_speed, Y_speed) {}
	
	void movementBrain()
	{

	}

	void update()
	{
		movementBrain();
	}
	
};


struct World
{
	terrain* map = new terrain[(c_world_size * c_world_size)];
	

	World()
	{
		//init sand 0-999
		for (uint16_t x = 0; x <= c_world_size - 1; x++)
		{
			for (uint16_t y = 0; y <= c_world_size - 1; y++)
			{
				map[getPos(x,y)] = terrain::sand;
			}
		}

		//random init water
		for (uint16_t x = 0; x <= c_world_size - 1; x++)
		{
			for (uint16_t y = 0; y <= c_world_size - 1; y++)
			{
				if(std::rand() % c_water_spawn_probability == 0)
				{
					spawnWater(x, y, (uint16_t)((rand() % c_water_potential_force) + c_water_base_force));
				}
			}
		}

		//random init cactus
		for (uint16_t x = 0; x <= c_world_size - 1; x++)
		{
			for (uint16_t y = 0; y <= c_world_size - 1; y++)
			{
				if(std::rand() % c_cactus_spawn_probability == 0)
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
					if (new_x + 1 <= c_world_size - 1)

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
					if (new_y + 1 <= c_world_size - 1)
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
	Player player(world.map, c_x_player_position, c_y_player_position, c_x_player_speed, c_x_player_speed);

	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD home = { 0,0 };


	while (true)
	{
		//input handling
		player.update();
		

		//creating frame buffer
		std::string buffer = "";

		//rendering
		for (short y = player.y + c_camera_size_y; y >= player.y - c_camera_size_y; y--)
		{
			for (short x = player.x - c_camera_size_x; x <= player.x + c_camera_size_x; x++)
			{
				if (x == player.x && y == player.y)
				{
					
					buffer.append("\033[97m@");
				}
				else if (world.map[getPos(x, y)] == terrain::sand)
				{
					buffer.append("\033[33m`");
				}
				else if (world.map[getPos(x, y)] == terrain::water)
				{
					buffer.append("\033[94m~");
				}
				else if (world.map[getPos(x, y)] == terrain::cactus)
				{
					buffer.append("\033[92m*");
				}


			}
			buffer.push_back('\n');
		}

		SetConsoleCursorPosition(hOut, home);

		std::cout << buffer;

		Sleep(20);
		
	}
}



