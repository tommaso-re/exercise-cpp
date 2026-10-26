#include <iostream>







enum class tile : char
{
    grass = '-',
    water = '~',
    mountain = '#',
};

unsigned int my_rand() {
    static unsigned int seed = 42; 
    seed ^= (seed << 13);
    seed ^= (seed >> 17);
    seed ^= (seed << 5);
    return seed;
}

int main()
{

    constexpr short max_y = 20;
    constexpr short max_x = 100;
    tile tile_map[max_y][max_x];

    for (int y = 0; y < max_y; ++y)
    {
        for (int x = 0; x < max_x; ++x)
        {
            unsigned int r = my_rand() % 3;

            if (r == 0)
                tile_map[y][x] = tile::grass;
            else if (r == 1)
                tile_map[y][x] = tile::water;
            else
                tile_map[y][x] = tile::mountain;
        }
    }

    for (int y = 0; y < max_y; ++y)
    {
        for (int x = 0; x < max_x; ++x)
        {
            std::cout << (char)tile_map[y][x];
        }
        std::cout << std::endl;
    }


}