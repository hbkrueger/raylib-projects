#pragma once
#include "raylib.h"
#include "object.h"
#include "Vector_2D.h"
#include <iostream>

class Line {
public:
	void Draw(Vector_2D pos, Vector_2D vector, float thickness, Color color) {

		Vector_2D dir = vector.unit();
		Vector2 start = { pos.x, pos.y };
		Vector2 end = { pos.x + dir.x * 100, pos.y + dir.y * 100 };

		DrawLineEx(start, end, thickness, color);
	}
};