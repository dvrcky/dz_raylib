#include "raylib.h"

#include <cmath>
#include <sys/types.h>

const char* title = "Highway";
const uint screen_width = 1024;
const uint screen_height = 780;
const uint target_fps = 60;

int main() {
	InitWindow(screen_width, screen_height, title);
	SetTargetFPS(target_fps);

	while (!WindowShouldClose()) {
		BeginDrawing();

		ClearBackground(RAYWHITE);

		EndDrawing();
	}

	CloseWindow();
	return 0;

	return 0;
}
