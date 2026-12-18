#ifndef CAR_HH
#define CAR_HH

#include "raylib.h"

class car {
private:
	double speed;
	Color color;
	double x;
	double y;

public:
	car(double speed, Color color, double x, double y);

	double get_speed() const;
	Color get_color() const;
	double get_x() const;
	double get_y() const;

	~car();
};

#endif
