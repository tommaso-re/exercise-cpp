#pragma once
#include "core.h"

namespace eng
{

	struct Vec2
	{
		f32 x, y;

		Vec2();

		Vec2(float x, float y);

		void Add(f32 X, f32 Y);

		void Sub(f32 X, f32 Y);

		void Add(Vec2 vec);

		void Sub(Vec2 vec);

		void Zero();

	};

	f32 Length(Vec2 vec);

	f32 Distance(Vec2 v1, Vec2 v2);

}
