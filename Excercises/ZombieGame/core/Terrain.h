#pragma once
#include <iostream>
#include <string>

constexpr const char* RESET = "\033[0m";
constexpr const char* BLACK = "\033[30m";
constexpr const char* RED = "\033[31m";
constexpr const char* GREEN = "\033[32m";
constexpr const char* YELLOW = "\033[33m";
constexpr const char* BLUE = "\033[34m";
constexpr const char* MAGENTA = "\033[35m";
constexpr const char* CYAN = "\033[36m";
constexpr const char* WHITE = "\033[37m";

enum class Terrain : unsigned char
{
    grass,
    water,
    rock,
};

std::string terrain_to_string(Terrain t);
