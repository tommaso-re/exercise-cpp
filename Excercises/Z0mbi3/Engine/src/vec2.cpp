#include "vec2.h"
#include "math.h"

namespace eng
{

	Vec2::Vec2()
	{
		x = 0.0f;
		y = 0.0f;
	}

	Vec2::Vec2(f32 X, f32 Y)
		:x(X), y(Y) {
	};

	void Vec2::Add(f32 X, f32 Y)
	{
		x += X;
		y += Y;
	}
	void Vec2::Sub(f32 X, f32 Y)
	{
		x -= X;
		y -= Y;
	}
	void Vec2::Add(Vec2 vec)
	{
		x += vec.x;
		y += vec.y;
	}
	void Vec2::Sub(Vec2 vec)
	{
		x -= vec.x;
		y -= vec.y;
	}
	void Vec2::Zero()
	{
		x = 0.0f;
		y = 0.0f;
	}


	f32 Length(Vec2 vec)
	{
		return sqrt(vec.x * vec.x + vec.y * vec.y);
	}
}
