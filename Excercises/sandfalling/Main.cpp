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
	for (short x = 0; x >= right_wall - 1; x++)
	{
		for (short y = 0; y >= ceiling - 1; y++)
		{
			world[x][y] = object::nothing;
		}
	}

	while (true)
	{
		world[15][20] = object::sand;

		

		for (short x = right_wall - 1; x > 0; x--)
		{
			for (short y = ceiling - 1; y > 0; y--)
			{
				fall(x, y);
			}
		}

		for (short y = ceiling - 1; y > 0; y--)
		{
			for (short x = right_wall - 1; x > 0; x--)
			{
				if (world[x][y] == object::nothing)
				{
					std::cout << "~";
				}
				else
				{
					std::cout << "#";
				}
					
			}
			std::cout << std::endl;
		}
		Sleep(1000);
		system("cls");

	}
}
