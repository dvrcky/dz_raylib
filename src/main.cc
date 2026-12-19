#include "raylib.h"
#include "main.hh"
#include "car.hh"

#include <climits>
#include <sys/types.h>
#include <vector>

using namespace std;

int main() {
	InitWindow(screen_width, screen_height, title);
	SetTargetFPS(target_fps);

	std::vector<int> codepoints;
	for (int c = 32; c <= 126; ++c) codepoints.push_back(c);
	for (int c = 0x0400; c <= 0x04FF; ++c) codepoints.push_back(c);

	const char* font_path = TextFormat("%sassets/RussoOne-Regular.ttf",
	                                    GetApplicationDirectory());
	Font font = LoadFontEx(font_path, 32,
	                       codepoints.data(), (int)codepoints.size());

	vector<car> left_cars;
	vector<car> right_cars;

	int spawned = 0;
	int passed = 0;
	int crashes = 0;

	auto update_lane = [](vector<car>& cars, float dt, int direction, int& crash_count) {
		for (size_t i = 0; i < cars.size(); ++i) {
			int gap = INT_MAX;
			float ahead_speed = 0.0f;
			for (size_t j = 0; j < cars.size(); ++j) {
				if (i == j) continue;
				const int dx = (direction == 1)
					? cars[j].get_x() - cars[i].get_x()
					: cars[i].get_x() - cars[j].get_x();
				if (dx <= 0) continue;
				const int bumper_gap = dx - cars[i].get_width();
				if (bumper_gap < gap) {
					gap = bumper_gap;
					ahead_speed = cars[j].get_speed();
				}
			}
			if (cars[i].drive(dt, gap, ahead_speed)) {
				++crash_count;
			}
		}

		for (auto& c : cars) {
			c.update(direction * dt);
		}
	};

	float spawn_timer = 0;
	float next_interval = GetRandomValue(100, 500) / 100.0f;

	while (!WindowShouldClose()) {
		const float dt = GetFrameTime();

		spawn_timer += dt;
		if (spawn_timer >= next_interval) {
			const int speed = GetRandomValue(car_min_speed, car_max_speed);
			switch (GetRandomValue(1, 2)) {
				case 1: {
					bool free = true;
					for (const auto& c : left_cars) {
						if (c.get_x() < left_spawn_x + 2 * car_width) {
							free = false;
							break;
						}
					}
					if (free) {
						++spawned;
						left_cars.emplace_back(left_spawn_x, left_spawn_y,
							car_width, car_height, BLUE, speed);
					}
					break;
				}
				case 2: {
					bool free = true;
					for (const auto& c : right_cars) {
						if (c.get_x() + c.get_width() > right_spawn_x - car_width) {
							free = false;
							break;
						}
					}
					if (free) {
						++spawned;
						right_cars.emplace_back(right_spawn_x, right_spawn_y,
							car_width, car_height, BLUE, speed);
					}
					break;
				}
			}

			spawn_timer -= next_interval;
			next_interval = GetRandomValue(100, 500) / 100.0f;
		}

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			const Vector2 mouse = GetMousePosition();
			bool hit = false;
			for (auto& c : left_cars) {
				if (CheckCollisionPointRec(mouse, c.bounds())) {
					c.force_slow(slow_speed, slow_time);
					hit = true;
					break;
				}
			}
			if (!hit) {
				for (auto& c : right_cars) {
					if (CheckCollisionPointRec(mouse, c.bounds())) {
						c.force_slow(slow_speed, slow_time);
						break;
					}
				}
			}
		}

		update_lane(left_cars, dt, +1, crashes);
		update_lane(right_cars, dt, -1, crashes);

		for (size_t i = 0; i < left_cars.size();) {
			if (left_cars[i].get_x() + left_cars[i].get_width() > road_end) {
				left_cars.erase(left_cars.begin() + i);
				++passed;
			} else {
				++i;
			}
		}

		for (size_t i = 0; i < right_cars.size();) {
			if (right_cars[i].get_x() < road_start) {
				right_cars.erase(right_cars.begin() + i);
				++passed;
			} else {
				++i;
			}
		}


		BeginDrawing();

		ClearBackground(RAYWHITE);
		highway.draw();

		for (auto& car : right_cars) car.draw();
		for (auto& car : left_cars) car.draw();

		int crashed = 0;
		int car_count = 0;
		float speed_sum = 0.0f;
		for (const auto& c : left_cars) {
			if (c.get_state() == car_state::crashed) ++crashed;
			speed_sum += c.get_speed();
			++car_count;
		}
		for (const auto& c : right_cars) {
			if (c.get_state() == car_state::crashed) ++crashed;
			speed_sum += c.get_speed();
			++car_count;
		}
		const float avg_speed = car_count > 0 ? speed_sum / car_count : 0.0f;
		DrawTextEx(font,
		           TextFormat("машин: %d  врезались (сейчас): %d  врезались (всего): %d",
		                      car_count, crashed, crashes),
		           {10.0f, (float)(screen_height - 30)}, 20.0f, 1.0f, DARKGRAY);
		DrawTextEx(font,
		           TextFormat("появилось: %d  уехало: %d  ср скорость: %.0f px/s",
		                      spawned, passed, avg_speed),
		           {10.0f, (float)(screen_height - 55)}, 20.0f, 1.0f, DARKGRAY);
		DrawTextEx(font, "нажмите по машинке для остановки",
		           {10.0f, (float)(screen_height - 80)}, 20.0f, 1.0f, DARKGRAY);

		EndDrawing();
	}

	UnloadFont(font);
	CloseWindow();
	return 0;
}
