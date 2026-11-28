#pragma once
#include <iostream>
#include "Vector_2D.h"
#include "raylib.h"
#include "Line.h"


class Object {
private:
	double m;
	double r;

public:
	Vector_2D pos;
	Vector_2D v;
	Vector_2D a;
	Vector_2D f;
	Vector_2D gravity = { 0, 981 * m };

	Line v_line;
	Line f_line;

	Object(Vector_2D pos, Vector_2D v, double m, double r) : pos(pos), v(v), m(m), r(r){}

	// Calculate position from force
	void update_pos() {
		float dt = GetFrameTime();

		apply_force(gravity);

		a = f / m;

		v += a * dt;

		pos += v * dt;

		// Edge collisions
		if (CheckCollisionCircleLine(pos.toRaylibVector(), r, { 0, 1000 }, { 1000, 1000 })) {
			v.y = -v.y * 0.8;
			pos.y = 1000 - r; 
		}
		else if (CheckCollisionCircleLine(pos.toRaylibVector(), r, { 0, 0, }, { 0, 1000 })) {
			v.x = -v.x * 0.8;
			pos.x = 0 + r;
		}
		else if (CheckCollisionCircleLine(pos.toRaylibVector(), r, { 1000, 0, }, { 1000, 1000 })) {
			v.x = -v.x * 0.8;
			pos.x = 1000 - r;
		}

		if (v.magnitude() < 15) {
			v.set_zero();
		}

		// clear force
		f.set_zero();


	}

	// Add force
	void apply_force(Vector_2D added_f) { 
		f += added_f;
	}

	double get_mass() {
		return m;
	}

	double get_r() {
		return r;
	}
};