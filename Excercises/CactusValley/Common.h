#pragma once 
#include <stdint.h>


enum class terrain : uint8_t
{
	sand,
	water,
	cactus,
	player,
};

enum class direction : uint8_t
{
	up,
	down,
	left,
	right,
};

//general
extern uint8_t c_camera_size_x;
extern uint8_t c_camera_size_y;

//world
extern uint16_t c_world_size;
extern uint16_t c_water_potential_force;
extern uint16_t c_water_base_force;
extern uint32_t c_water_spawn_probability;
extern uint16_t c_cactus_spawn_probability;

//player
extern uint16_t c_x_player_position;
extern uint16_t c_y_player_position;
extern float c_x_player_speed;
extern float c_y_player_speed;