#pragma once
#include "Common.h"


//general
uint8_t c_camera_size_y = 25;
uint8_t c_camera_size_x = 80;


//world
uint16_t c_world_size = 10000;
uint16_t c_water_potential_force = 300;
uint16_t c_water_base_force = 50;
uint32_t c_water_spawn_probability = 50000;		//the less,more water
uint16_t c_cactus_spawn_probability = 500;		//the less,more cactus

//player
uint16_t c_x_player_position = 5000;
uint16_t c_y_player_position = 5000;
float c_x_player_speed = 0.15;
float c_y_player_speed = 0.1;