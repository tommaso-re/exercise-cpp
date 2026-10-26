#include <iostream>
#include "Terrain.h"

std::string terrain_to_string(Terrain t)
{
    switch (t)
    {
    case Terrain::grass:
        return std::string(GREEN) + "%" + RESET;
    case Terrain::water:
        return std::string(BLUE) + "~" + RESET;
    case Terrain::rock:
        return std::string(WHITE) + "#" + RESET;
    }
}
