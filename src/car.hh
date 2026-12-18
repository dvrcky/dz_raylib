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

enum class car_state {
	cruising,
	braking,
	accelerating,
	crashed
};

class car: public game_object {
private:
	float		speed;
	float		desired_speed;
	float		x_remainder;
	car_state	state;
	float		crash_timer;
	float		slow_timer;
	float		slow_speed;
	float		reaction_timer;

public:
	car(int x, int y,
	 int width, int height, Color color, int speed);

	float 		get_speed() const;
	car_state	get_state() const;

	void 		force_slow(float target_speed, float duration);
	bool 		drive(float dt, int gap, float ahead_speed);
	void 		update(float dt);
	void 		draw() const override;
};

#endif
