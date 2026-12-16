#include <iostream>
#include <stdlib.h>
#include <windows.h>

enum class object : short
{
	nothing,
	sand
};

constexpr short ceiling = 40;
constexpr short right_wall = 40;

object world[ceiling][right_wall];

std::string buffer;


void fall(short x, short y)
{
	if (y == 0)
	{
		return;
	}
	else if (world[x][y] == object::sand && world[x][y - 1] == object::nothing)
	{
		world[x][y] = object::nothing;
		world[x][y - 1] = object::sand;
	}
	else if (world[x][y] == object::sand && world[x + 1][y - 1] == object::nothing && x + 1 != right_wall)
	{
		world[x][y] = object::nothing;

		world[x + 1][y - 1] = object::sand;
	}
	else if (world[x][y] == object::sand && world[x - 1][y - 1] == object::nothing && x - 1 != -1)
	{
		world[x][y] = object::nothing;
		world[x - 1][y - 1] = object::sand;
	}

}

int main()
{
	//init
	for (short x = 0; x <= right_wall - 1; x++)
	{
		for (short y = 0; y <= ceiling - 1; y++)
		{
			world[x][y] = object::nothing;
		}
	}

	int a = 0;

	while (true)
	{
		buffer = "";

		//spawning
		if (a % 2 == 0)
		{
			world[15][20] = object::sand;
			world[17][20] = object::sand;
		}

		a++;
		
		//updating
		for (short x = 0; x < right_wall - 1; x++)
		{
			for (short y = 0 ; y < ceiling - 1; y++)
			{
				fall(x, y);
			}
		}

		//updating frame-buffer
		for (short y = ceiling - 1; y >= 0; y--)
		{
			for (short x = right_wall - 1; x >= 0; x--)
			{
				if (world[x][y] == object::nothing)
				{
					buffer.push_back(' ');
				}
				else
				{
					buffer.push_back('#');
				}

			}
			buffer.push_back('\n');
		}
		//rendering
		std::cout << buffer;

		Sleep(100);
		system("cls");

	}
}
