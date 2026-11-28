#define RAYGUI_IMPLEMENTATION
#define _CRT_SECURE_NO_WARNINGS
#include "raygui.h"
#include "raylib.h"
#include "math.h"
#include <vector>
#include <algorithm>

enum GrainPositionResult
{
	Left,
	Right,
	Below
};

GrainPositionResult CheckGrainPosition(std::vector<Vector2>& grain_coords, Vector2& chosen_grain, int grain_size);

int main() {
	// CONFIG
	const int screen_width = 1000;
	const int screen_height = 1200;
	const int grain_size = 15;
	float speed_multiplier = 2.0;
	const Color grain_color = RAYWHITE;

	std::vector<Vector2> grain_coords;
	Vector2 rd_mouse_pos;
	double last_update = 0;
	const int bottom = screen_height - grain_size;
	bool grain_exists[screen_width / grain_size][screen_height / grain_size] = {};

	InitWindow(screen_width, screen_height, "Sand Simulator");
	SetTargetFPS(60);

	// Game loop
	while (!WindowShouldClose()) {

		double current_time = GetTime();

		BeginDrawing();
		ClearBackground(BLACK);

		GuiSetStyle(DEFAULT, TEXT_SIZE, screen_height / 40);
		GuiSlider({75, 25, 500, 30}, "Slow", "Fast", &speed_multiplier, 0.0, 4.0);

		// Clear grid array and fill again
		for (int x = 0; x < screen_width / grain_size; x++) {
			for (int y = 0; y < screen_height / grain_size; y++) {
				grain_exists[x][y] = false;
			}
		}
		for (const auto& coord : grain_coords) {
			int gridX = static_cast<int>(coord.x) / grain_size; 
			int gridY = static_cast<int>(coord.y) / grain_size;

			grain_exists[gridX][gridY] = true;
		}

		// Update every grain's position conditionally 
		if (current_time - last_update >= 0.1 / speed_multiplier) {
			for (auto& grain : grain_coords) {
				int gridX = static_cast<int>(grain.x) / grain_size; // gather position of grain
				int gridY = static_cast<int>(grain.y) / grain_size;

				// move down if below is available
				if (
					grain.y != bottom
					&& !grain_exists[gridX][gridY + 1]
					)
				{
					grain.y += grain_size;
				}

			}
			last_update = current_time;
		}


		// Round down mouse x,y coord
		float rd_mousex = floor(float(GetMouseX() / grain_size)) * grain_size;
		float rd_mousey = floor(float(GetMouseY() / grain_size)) * grain_size;
		rd_mouse_pos = { rd_mousex, rd_mousey };

		if ( // gather mouse position and add to vector
			IsMouseButtonDown(0) 
			&& GetMouseY() > screen_height / 10
			) 
		{  
			grain_coords.push_back(rd_mouse_pos);
		}
		for (const auto& coord : grain_coords) {
			DrawRectangleV(coord, { grain_size, grain_size }, grain_color); // draw grain
		}

		EndDrawing();
	}

	CloseWindow();
	return 0;
}

GrainPositionResult CheckGrainPosition(std::vector<Vector2>& grain_coords, Vector2& chosen_grain, int size) {
	for (Vector2 comparing_grain : grain_coords) {
		if (comparing_grain.x == chosen_grain.x && comparing_grain.y == chosen_grain.y + size) {
			return Below;
		}

	}

}