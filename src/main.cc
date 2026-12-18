#include "raylib.h"
#include "main.hh"
#include "car.hh"

#include <algorithm>
#include <sys/types.h>
#include <vector>

using namespace std;

static const Color palette[] = { RED, BLUE, GREEN, ORANGE, PURPLE, MAROON, DARKBLUE, LIME };
static const int palette_size = sizeof(palette) / sizeof(palette[0]);

int main() {
	InitWindow(screen_width, screen_height, title);
	SetTargetFPS(target_fps);

	vector<car> left_cars;
	vector<car> right_cars;

	float spawn_timer = 0;
	float next_interval = GetRandomValue(100, 500) / 100.0f;

	while (!WindowShouldClose()) {
		const float dt = GetFrameTime();

		spawn_timer += dt;
		if (spawn_timer >= next_interval) {
			const Color car_color = palette[GetRandomValue(0, palette_size - 1)];
			const int speed = GetRandomValue(car_min_speed, car_max_speed);
			switch (GetRandomValue(1, 2)) {
				case 1:
					left_cars.emplace_back(left_spawn_x, left_spawn_y,
						car_width, car_height, car_color, speed);
					break;
				case 2:
					right_cars.emplace_back(right_spawn_x, right_spawn_y,
						car_width, car_height, car_color, speed);
					break;
			}

			spawn_timer -= next_interval;
			next_interval = GetRandomValue(100, 500) / 100.0f;
		}

		for (size_t i = 0; i < left_cars.size();) {
			left_cars[i].update(dt);
			if (left_cars[i].get_x() + left_cars[i].get_width() > road_end) {
				left_cars.erase(left_cars.begin() + i);
			} else {
				++i;
			}
		}

		for (size_t i = 0; i < right_cars.size();) {
			right_cars[i].update(-dt);
			if (right_cars[i].get_x() < road_start) {
				right_cars.erase(right_cars.begin() + i);
			} else {
				++i;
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
