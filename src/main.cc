#include "raylib.h"
#include "main.hh"
#include "car.hh"

#include <algorithm>
#include <sys/types.h>
#include <vector>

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
	vector<car> left_cars {c};

	car c2(road_end - car_width,
		road_y + road_height / 4 - car_height / 2,
		car_width, car_height, GREEN, car_speed);
	vector<car> right_cars {c2};

	while (!WindowShouldClose()) {
		const float dt = GetFrameTime();

		for (auto& car : left_cars) {
			car.update(dt);
			if (car.get_x() + car.get_width() > road_end) {
				car.translate(road_start - car.get_x(), 0);
			}
		}
		for (auto& car : right_cars) {
			car.update(-dt);
			if (car.get_x() + car.get_width() < road_start) {
				car.translate(road_end - car.get_width() - car.get_x(), 0);
			}
		}


		BeginDrawing();

		ClearBackground(RAYWHITE);
		highway.draw();

		for (auto& car : right_cars) car.draw();
		for (auto& car : left_cars) car.draw();

		EndDrawing();
	}

	CloseWindow();
	return 0;
}
