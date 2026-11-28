#include "raylib.h"

int main() {
	InitWindow(1500, 1500, "Name");
	SetTargetFPS(60);

		while (!WindowShouldClose()) {
			BeginDrawing();
			ClearBackground(BLACK);

			EndDrawing();
		}
		CloseWindow;
		return 0;
	}
