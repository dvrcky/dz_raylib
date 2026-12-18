#include "raylib.h"
#include "main.hh"
#include "car.hh"

#include <sys/types.h>

using namespace std;

int main() {
	InitWindow(screen_width, screen_height, title);
	SetTargetFPS(target_fps);

	const int road_y = highway.get_y();
	const int road_height = highway.get_height();

	const int road_end = highway.get_x() + highway.get_width();
	const int road_start = highway.get_x();

	car c(highway.get_x(),
	      road_y + 3 * road_height / 4 - car_height / 2,
	      car_width, car_height, RED, car_speed);

	car c2(road_end - car_width,
		road_y + road_height / 4 - car_height / 2,
		car_width, car_height, GREEN, car_speed);

	while (!WindowShouldClose()) {
		const float dt = GetFrameTime();

		c.update(dt);
		c2.update(-dt);

		if ((c.get_x() + c.get_width()) > road_end) {
			c.translate(road_start - c.get_x(), 0);
		}

		if (c2.get_x() + c2.get_width() < road_start) {
			c2.translate(road_end - c2.get_width() - c2.get_x(), 0);
		}

		BeginDrawing();

		ClearBackground(RAYWHITE);
		highway.draw();
		c.draw();
		c2.draw();

		EndDrawing();
	}

	CloseWindow();
	return 0;
}
