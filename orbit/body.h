#pragma once
#include "Vector_2D.h"
#include "raylib.h"
#include "math.h"
#include <vector>

class Body {
private:
	double m;
	double r;
	std::vector<Vector_2D> trail;
	Color color;

public:
	Vector_2D pos;
	Vector_2D v;
	Vector_2D a;
	Vector_2D f;

	Body(Vector_2D pos, Vector_2D v, double m, double r, Color color) : pos(pos), v(v), m(m), r(r), color(color){}

	void update() {
		float dt = GetFrameTime() * 150000; // 1000 for solar system |||||| 2000000 for 3 body
		trail.push_back(pos);

		a = f / m;

		v += a * dt;

		pos += v * dt;

		// clear force
		f.set_zero();
	}

	// Add force
	void apply_force(Vector_2D added_f) {
		f += added_f;
	}

	const double get_mass() {
		return m;
	}

	const double get_r() {
		return r;
	}

	const std::vector<Vector_2D>& get_trail() const {
		return trail;
	}

	const Color get_color() const {
		return color;
	}

};