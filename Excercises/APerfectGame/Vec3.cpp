#include "Vec3.h"
#include <iostream>

namespace vec3
{
	Vec3::Vec3()
		:X(0.0f), Y(0.0f), Z(0.0f) {
	}

	Vec3::Vec3(const float x, const float y, const float z)
		:X(x), Y(y), Z(z) {
	}


	void Vec3::Add(const float x, const float y, const float z)
	{
		X += x;
		Y += y;
		Z += z;
	}

	void Vec3::Sub(const float x, const float y, const float z)
	{
		X -= x;
		Y -= y;
		Z -= z;
	}


	float Length(const Vec3 vec)
	{
		return std::sqrt(vec.X * vec.X + vec.Y * vec.Y + vec.Z * vec.Z);
	}

	Vec3 Normalize(const Vec3 vec)
	{
		float lenght = Length(vec);
		return Vec3(vec.X / lenght, vec.Y / lenght, vec.Z / lenght);
	}

	float Distance(const Vec3 v1, const Vec3 v2)
	{
		float dx = v1.X - v2.X;
		float dy = v1.Y - v2.Y;
		float dz = v1.Z - v2.Z;
		return Length(Vec3(dx, dy, dz));
	}

}