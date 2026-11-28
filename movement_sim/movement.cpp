#include "raylib.h"
#include "object.h"
#include "Line.h"
#include "World.h"
#include <random>


int main() {
	InitWindow(1000, 1000, "Particle Movement Simulator");
	SetTargetFPS(60);

	// Create objects

	std::vector<Object> object_vector;

	for (int i = 0; i < 10; i++) {
		object_vector.push_back(Object({ double(rand() % 1000), double(rand() % 1000) }, { double(rand() % 1000), double(rand() % 1000) }, 10, 30));
	}
	World world(object_vector);

		while (!WindowShouldClose()) {
			BeginDrawing();
			ClearBackground(BLACK);

			// Update world
			world.update();

			// Draw world
			world.draw();

			EndDrawing();
		}
		CloseWindow;
		return 0;
	}
