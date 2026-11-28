#pragma once
#include <vector>
#include "Body.h"
#include <stdio.h>
#include <math.h>

const double m_scalar = 4.5e9;; // 4.5e9 -> solar system ||||||| 20000000 -> 3 body

class World {
private:
	static constexpr double G = 6.67e-11;
public:

	void apply_attr(std::vector<Body>& bodies) {
		int num_bodies = bodies.size();

		for (int i = 0; i < num_bodies; i++) {
			for (int j = i + 1; j < num_bodies; j++) {
				bodies[i].apply_force(calc_attr(bodies[j], bodies[i]));
	
				bodies[j].apply_force(calc_attr(bodies[i], bodies[j]));
			}
		}
	}

	Vector_2D calc_attr(Body& body1, Body& body2) {

		Vector_2D displacement = body2.pos - body1.pos;

		Vector_2D attr_force = 
			displacement * -G *
			(body1.get_mass() * body2.get_mass()) /
			pow(displacement.magnitude(), 3);

		return attr_force;
	}

	void update(std::vector<Body>& bodies) {
		apply_attr(bodies);
		for (Body& body : bodies) {
			body.update();
		}
	}

	void draw(const std::vector<Body> bodies) {
		// draw all trails
		for (Body body : bodies) {
			for (const Vector_2D& trail_pos : body.get_trail()) {
				DrawCircleV((trail_pos / m_scalar).toRaylibVector(), 2, body.get_color());
			}
		}
		// draw all bodies
		for (Body body : bodies) {
			DrawCircleV((body.pos / m_scalar).toRaylibVector(), body.get_r(), body.get_color());
		}
	}
};