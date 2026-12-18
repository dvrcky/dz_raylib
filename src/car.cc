#include "car.hh"


/* ------------- ВСЁ ДЛЯ ГЕЙМ ОБЖЕКТА ---------------------- */
game_object::game_object(int x, int y,
		int width, int height, Color color): x(x), y(y),
	width(width), height(height), color(color) {}

int 	game_object::get_x() const { return x; }
int 	game_object::get_y() const { return y; }
Color 	game_object::get_color() const { return color; }
int 	game_object::get_height() const { return height; }
int 	game_object::get_width() const { return width; }

void 	game_object::translate(int dx, int dy) {
    x += dx;
    y += dy;
}

Rectangle game_object::bounds() const {
    return {static_cast<float>(x), static_cast<float>(y),
            static_cast<float>(width), static_cast<float>(height)};
}

void game_object::draw() const {
    DrawRectangleRec(bounds(), color);
}
/* -------------------------------------------------------------- */


/* ---------- ВСЁ ДЛЯ ТАЧКИ ------------ */
car::car(int x, int y,
		 int width, int height, Color color, int speed):
	game_object(x, y, width, height, color),
	speed(static_cast<float>(speed)),
	desired_speed(static_cast<float>(speed)),
	x_remainder(0.0f),
	state(car_state::cruising),
	crash_timer(0.0f),
	slow_timer(0.0f),
	slow_speed(0.0f),
	reaction_timer(0.0f) {}

float car::get_speed() const { return speed; }
car_state car::get_state() const { return state; }

void car::force_slow(float target_speed, float duration) {
    slow_speed = target_speed;
    slow_timer = duration;
}

bool car::drive(float dt, int gap, float ahead_speed) {
    constexpr float brake_decel = 200.0f;
    constexpr float accel = 120.0f;
    constexpr int safe_gap_factor = 3;
    constexpr float crash_pause = 3.0f;
    constexpr float reaction_delay = 0.7f;

    if (state == car_state::crashed) {
        speed = 0.0f;
        crash_timer -= dt;
        if (crash_timer <= 0.0f) {
            crash_timer = 0.0f;
            state = car_state::cruising;
        }
        return false;
    }

    if (gap < get_width()) {
        speed = 0.0f;
        x_remainder = 0.0f;
        state = car_state::crashed;
        crash_timer = crash_pause;
        reaction_timer = 0.0f;
        return true;
    }

    if (slow_timer > 0.0f) {
        slow_timer -= dt;
        if (speed > slow_speed) {
            speed -= 1200.0f * dt;
            if (speed < slow_speed) speed = slow_speed;
        }
        state = car_state::braking;
        return false;
    }

    const int safe_gap = safe_gap_factor * get_width();

    if (gap < safe_gap && speed > ahead_speed) {
        state = car_state::braking;
        reaction_timer += dt;
        if (reaction_timer >= reaction_delay) {
            speed -= brake_decel * dt;
            if (speed < ahead_speed) speed = ahead_speed;
            if (speed < 0.0f) speed = 0.0f;
        }
        return false;
    }

    reaction_timer = 0.0f;

    if (speed < desired_speed) {
        if (gap < safe_gap) {
            state = car_state::braking;
            return false;
        }
        state = car_state::accelerating;
        speed += accel * dt;
        if (speed > desired_speed) speed = desired_speed;
        return false;
    }

    state = car_state::cruising;
    return false;
}

void car::update(float dt) {
    x_remainder += speed * dt;
    const int step = static_cast<int>(x_remainder);
    x_remainder -= step;
    translate(step, 0);
}

void car::draw() const {
    Color color = get_color();

    switch (state) {
        case car_state::braking:      color = ORANGE; break;
        case car_state::accelerating: color = LIME;   break;
        case car_state::crashed:      color = RED;    break;
        case car_state::cruising:     break;
    }

    DrawRectangleRec(bounds(), color);

    if (state == car_state::crashed) {
        DrawRectangleLinesEx(bounds(), 2.0f, BLACK);
    }
}
/* -------------------------------------- */


/* ---------- ВСЁ ДЛЯ ДОРОГИ ------------ */
road::road(int x, int y, int width, int height, Color asphalt_color)
	: game_object(x, y, width, height, asphalt_color) {}

void road::draw() const {
	game_object::draw();

	const int dash_width = 30;
	const int dash_height = 6;
	const int gap = 30;
	const int dash_y = get_y() + get_height() / 2 - dash_height / 2;
	const int right = get_x() + get_width();

	for (int dash_x = get_x(); dash_x + dash_width <= right;
	     dash_x += dash_width + gap) {
		DrawRectangle(dash_x, dash_y, dash_width, dash_height, RAYWHITE);
	}
}
/* -------------------------------------- */


