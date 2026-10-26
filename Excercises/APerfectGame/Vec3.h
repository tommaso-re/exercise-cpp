#pragma once
namespace vec3
{



	struct Vec3
	{
		float X, Y, Z;

		Vec3();
		Vec3(const float x, const float y, const float z);

		void Add(const float x, const float y, const float z);

		void Sub(const float x, const float y, const float z);

	};

	float Length(const Vec3 vec);

	Vec3 Normalize(const Vec3 vec);

	float Distance(const Vec3 v1, const Vec3 v2);









}
