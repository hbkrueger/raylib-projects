#pragma once
#include <vector>
#include "object.h"
#include <stdio.h>
#include <math.h>

class World {
public:
	std::vector<Object> objects;

	World(std::vector<Object> o) : objects(o) {}

	void update() {
		for (Object &particle : objects) {
			particle.update_pos();
		}
	}

	void draw() {
		for (Object &particle : objects) {
			DrawCircleV(particle.pos.toRaylibVector(), particle.get_r(), WHITE);
		}
		check_collisions();
	}

	void check_collisions() {
		int num_objects = objects.size();

		// cycle through all objects
		for (int i = 0; i < num_objects; i ++) {
			for (int j = i + 1; j < num_objects; j++) {

				Object& object1 = objects[i];
				Object& object2 = objects[j];

				// detect collision
				if (CheckCollisionCircles(object1.pos.toRaylibVector(), object1.get_r(), object2.pos.toRaylibVector(), object2.get_r())) {

					// separate objects from overlap
					double distance = (object2.pos - object1.pos).magnitude();
					double overlap = object1.get_r() + object2.get_r() - distance;
					Vector_2D normal = (object2.pos - object1.pos).unit();
					object1.pos -= normal * (overlap / 2);
					object2.pos += normal * (overlap / 2);

					// calculate new velocities
					Vector_2D new_x = calc_collision(object1.v.x, object2.v.x, object1.get_mass(), object2.get_mass());
					Vector_2D new_y = calc_collision(object1.v.y, object2.v.y, object1.get_mass(), object2.get_mass());

					object1.v = { new_x.x, new_y.x };
					object2.v = { new_x.y, new_y.y };

				}
			}
		}
	}

	Vector_2D calc_collision(double v1i, double v2i, double m1, double m2) {
		double v1f = v1i * (m1 - m2) / (m1 + m2) + (2 * m2 * v2i) / (m1 + m2) ;
		double v2f = (2 * m1 * v1i) / (m1 + m2) + v2i * (m2 - m1) / (m1 + m2) ;

		return { v1f, v2f };
	}
};