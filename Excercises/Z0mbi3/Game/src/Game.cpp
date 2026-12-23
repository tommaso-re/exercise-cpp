#include "engine.h"
#include "raylib.h"

/*
	a game made with zero libraries (except raylib).
*/

int main()
{
	eng::f32 a = eng::Length(eng::Vec2(5,2));
	eng::f32 b = eng::Length(eng::Vec2(3,8));
	eng::f32 c = eng::Length(eng::Vec2(2,-6));
	eng::f32 distance = eng::Distance(eng::Vec2(5, 2), eng::Vec2(3, 8));

}