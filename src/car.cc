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
	game_object(x, y, width, height, color), speed(speed),
	x_remainder(0.0f) {}

int car::get_speed() const { return speed; }

void car::update(float dt) {
    // Копим дробную часть, иначе при dt=1/60 теряется скорость,
    // а при отрицательном dt — ещё и округление к нулю.
    x_remainder += speed * dt;
    const int step = static_cast<int>(x_remainder);
    x_remainder -= step;
    translate(step, 0);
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


