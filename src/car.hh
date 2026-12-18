#ifndef CAR_HH
#define CAR_HH

#include "raylib.h"

class game_object {
private:
	int 	x;
	int 	y;
	int 	width;
	int 	height;
	Color 	color;

public:
	game_object(int x, int y,
		int width, int height, Color color);
	virtual ~game_object() = default;

	int 	get_x() const;
	int 	get_y() const;
	Color 	get_color() const;
	int 	get_height() const;
	int 	get_width() const;
	void 	translate(int dx, int dy);

	Rectangle bounds() const;
	virtual void draw() const;
};

class road : public game_object {
public:
	road(int x, int y, int width, int height,
	     Color asphalt_color = DARKGRAY);

	void draw() const override;
};

class car: public game_object {
private:
	int speed;
	float x_remainder;

public:
	car(int x, int y,
	 int width, int height, Color color, int speed);

	int 	get_speed() const;
	void 	update(float dt);
};

#endif
