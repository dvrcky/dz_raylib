#include "car.hh"

car::car(double speed, Color color,
		 double x, double y):
	speed(speed), color(color), x(x), y(y) {};

double car::get_speed() const {
	return speed;
}

Color car::get_color() const {
	return color;
}
double car::get_x() const {
	return x;
}
double car::get_y() const {
	return y;
}


