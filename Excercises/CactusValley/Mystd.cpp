#include "Mystd.h"
#include "Common.h"

uint32_t getPos(uint16_t x, uint16_t y)
{
	return x * c_world_size + y;
}
