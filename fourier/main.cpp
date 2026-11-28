#define _CRT_SECURE_NO_WARNINGS
#define RAYGUI_IMPLEMENTATION

#include "raylib.h"
#include "raygui.h"

#include <math.h>
#include <vector>
#include <iostream>

#define M_PI 3.14159265358979323846

int main() {
	InitWindow(1500, 1500, "Fourier Visualization");
	SetTargetFPS(60);
	double time = 0;
	std::vector<double>wave1;
	std::vector<double>wave2;
	int origin = 500; // origin = (origin, origin)
	float num_circles = 1;

	while (!WindowShouldClose()) {
		ClearBackground(BLACK);

		int x1 = 300;
		int y1 = 500;

		int x2 = 300;
		int y2 = 1000;


		int prevx1;
		int prevy1;

		int prevx2;
		int prevy2;

		BeginDrawing();

		GuiSetStyle(DEFAULT, TEXT_SIZE, 50);
		GuiSetStyle(DEFAULT, TEXT_PADDING, 10);
		GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, ColorToInt(GRAY));

		GuiSetStyle(SLIDER, BASE_COLOR_NORMAL, ColorToInt(GRAY));
		GuiSetStyle(SLIDER, BASE_COLOR_FOCUSED, ColorToInt(GRAY));
		GuiSetStyle(SLIDER, BASE_COLOR_PRESSED, ColorToInt(BLACK));

		GuiSlider({ 75, 25, 500, 30 }, "1", "25", &num_circles, 1, 25);

		DrawText(TextFormat("Harmonics: %d", int(num_circles)), 230, 300, 25, LIGHTGRAY);
		DrawText(TextFormat("Harmonics: %d", int(num_circles)), 230, 800, 25, LIGHTGRAY);
		DrawText("Square wave Approximation:", 800, 300, 25, LIGHTGRAY);
		DrawText("Triangle wave Approximation:", 800, 800, 25, LIGHTGRAY);

		for (int i = 0; i < int(num_circles); i++) {
			int n = i * 2 + 1;
			prevx1 = x1;
			prevy1 = y1;

			double radius = 4 / (M_PI * n) * 100;
			x1 += radius * cos(n * time);
			y1 += radius * sin(n * time);

			DrawCircleLines(prevx1, prevy1, radius, WHITE); // circle outline
			DrawCircle(x1, y1, 4, WHITE); // outline dot
			DrawLine(prevx1, prevy1, x1, y1, WHITE); // inner circle line
		}

		wave1.insert(wave1.begin(), y1);

		for (int i = 0; i < wave1.size() - 1; i++) { // sine wave
			DrawLine(i + 200 + origin, wave1[i], i + 201 + origin, wave1[i + 1], WHITE);
		}
		DrawLine(x1, y1, 700, y1, WHITE); // connecting line

		if (wave1.size() > 500) {
			wave1.pop_back();
		}

		// ------------------------------------------------------
		for (int i = 0; i < int(num_circles); i++) {
			int sign = -1;
			if (i % 2 == 0) {
				sign = 1;
			}
			int n = i * 2 + 1;
			prevx2 = x2;
			prevy2 = y2;

			double radius = 8 / (pow(M_PI, 2) * pow(n, 2)) * 157.1;
			x2 += sign * radius * cos(n * time);
			y2 += sign * radius * sin(n * time);

			DrawCircleLines(prevx2, prevy2, radius, WHITE); // circle outline
			DrawCircle(x2, y2, 4, WHITE); // outline dot
			DrawLine(prevx2, prevy2, x2, y2, WHITE); // inner circle line
		}

		wave2.insert(wave2.begin(), y2);

		for (int i = 0; i < wave2.size() - 1; i++) { // sine wave
			DrawLine(i + 200 + origin, wave2[i], i + 201 + origin, wave2[i + 1], WHITE);
		}
		DrawLine(x2, y2, 700, y2, WHITE); // connecting 

		if (wave2.size() > 500) {
			wave2.pop_back();
		}



		EndDrawing();
		time += 0.03;
	}
	CloseWindow();
	return 0;
}
