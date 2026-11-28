#include "raylib.h"
#include <vector>

int main() {
    int width = 2800;
    int height = 1500;
    int scale = 1;

    Color mercury_color = { 177,173,173, 255 };
    Color venus_color = { 193,143,23, 255 };
    Color earth_color = { 107, 147, 214, 255 };
    Color mars_color = { 193,68,14, 255 };
    Color jupiter_color = { 227, 220, 203, 255 };
    Color saturn_color = { 234, 214, 184, 255 };
    Color ring_color = { 99, 90, 77, 255 };
    Color uranus_color = { 209,231,231, 255 };
    Color neptune_color = { 63,84,186, 255 };

    std::vector<Vector2> stars;



    InitWindow(width, height, "Simulation");

    // Main game loop
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        //Draw all stored star position
        for (const auto& star_pos : stars) {
            DrawCircleV(star_pos, 4, WHITE);
        }

        //Sun
        DrawCircle(-720, 750, 1441, ORANGE);

        //Mercury
        DrawCircle(800, 1000, 5, mercury_color);

        //Venus
        DrawCircle(900, 700, 13, venus_color);

        //Earth
        DrawCircle(1100, 870, 13, earth_color);

        //Mars
        DrawCircle(1300, 1050, 7, mars_color);
        
        //Jupiter
        DrawCircle(1700, 750, 148, jupiter_color);

        //Saturn
        DrawCircle(2000, 300, 124, saturn_color);
        DrawLine(1850, 248, 2150, 368, ring_color);
        DrawLine(1850, 249, 2150, 369, ring_color);
        DrawLine(1850, 250, 2150, 370, ring_color);
        DrawLine(1850, 251, 2150, 371, ring_color);
        DrawLine(1850, 252, 2150, 372, ring_color);

        //Uranus
        DrawCircle(2500, 900, 53, uranus_color);

        //Neptune
        DrawCircle(2600, 500, 51, neptune_color);

        //Check for press
        if (IsMouseButtonDown(0)) {
            stars.push_back(GetMousePosition());
        }

        //Clear stars
        if (IsKeyDown(KEY_ENTER)){
            stars.clear();
        }   

        EndDrawing();
    }

    // Close window and OpenGL context
    CloseWindow();
    return 0;
}
