#include "raylib.h"
#include "Body.h"
#include "World.h"
#include "Vector_2D.h"
#include <random>

int main() {
	InitWindow(2000, 1500, "Orbit Simulator");
	SetTargetFPS(60);

	// Create objects
	int choice;
	std::cout << "[1] 3 Body Problem\n[2] Solar System\n";
	std::cin >> choice;


// --------------------------3 BODY--------------------------
	if (choice == 1) {
		std::vector<Body> bodies = {
			Body(
				{ 850 * m_scalar, 500 * m_scalar }, // pos (pixels)
				{ 0, 50 },      // velocity (m/s)
				5e24,      // mass (kg)
				10,  // radius (pixels))
				GREEN
			),
			Body(
				{ 1150 * m_scalar, 500 * m_scalar }, // pos (m)
				{ 0, -50 },      // velocity (m/s)
				5e24,      // mass (kg)
				10,    // radius (pixels)
				BLUE
			),

			Body(
				{ 1000 * m_scalar, 759.81 * m_scalar }, // pos (m)
				{ -50, 0 },      // velocity (m/s)
				5e24,      // mass (kg)
				10,    // radius (pixels)
				RED
			)
		};

		World world;

		while (!WindowShouldClose()) {
			BeginDrawing();
			ClearBackground(WHITE);

			// Update world
			world.update(bodies);

			// Draw world
			world.draw(bodies);

			EndDrawing();
		}
	}
// --------------------------SOLAR SYSTEM--------------------------
	else if (choice == 2) {
		std::vector<Body> bodies = {
			Body( // sun
				{1000 * m_scalar, 750 * m_scalar},
				{0, 0},
				1.989e30,
				7,
				YELLOW
			),

			Body( // mercury
				{1012.9 * m_scalar, 750 * m_scalar},
				{0, 47400},
				3.3e23,
				3,
				GRAY
			),

			Body( // venus
				{1024.0 * m_scalar, 750 * m_scalar},
				{0, 35000},
				4.87e24,
				3,
				ORANGE
			),

			Body( // earth
				{1033.2 * m_scalar, 750 * m_scalar},
				{0, 29800},
				5.97e24,
				3,
				BLUE
			),

			Body( // mars
				{1050.6 * m_scalar, 750 * m_scalar},
				{0, 24100},
				6.42e23,
				3,
				RED
			),

			Body( // jupiter
				{1173.0 * m_scalar, 750 * m_scalar},
				{0, 13100},
				1.9e27,
				5,
				BROWN
			),

			Body( // saturn
				{1318.7 * m_scalar, 750 * m_scalar},
				{0, 9680},
				5.68e26,
				5,
				BROWN
			),

			Body( // uranus
				{1638.0 * m_scalar, 750 * m_scalar},
				{0, 6800},
				8.68e25,
				5,
				BLUE
			),

			Body( // neptune
				{1999.0 * m_scalar, 750 * m_scalar},
				{0, 5430},
				1.02e26,
				5,
				BLUE
			),
		};
		World world;

		while (!WindowShouldClose()) {
			BeginDrawing();
			ClearBackground(BLACK);

			// Update world
			world.update(bodies);

			// Draw world
			world.draw(bodies);

			EndDrawing();
		}
	}

	CloseWindow();
	return 0;
}

