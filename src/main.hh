#ifndef MAIN_HH
#define MAIN_HH

#include "car.hh"

const char* 		title 			= "Highway";
const unsigned int 	screen_width 	= 1024;
const unsigned int 	screen_height 	= 780;
const unsigned int 	target_fps 		= 60;
const road 			highway			(50, 50, 900, 100);
const int 			car_width 		= 60;
const int 			car_height 		= 26;
const int			car_max_speed 	= 150;
const int 			car_min_speed 	= 50;
const int 			road_y 			= highway.get_y();
const int 			road_height 	= highway.get_height();
const int 			road_end 		= highway.get_x() + highway.get_width();
const int 			road_start 		= highway.get_x();
const int 			left_spawn_x 	= highway.get_x();
const int 			left_spawn_y 	= road_y + 3 * road_height / 4 - car_height / 2;
const int 			right_spawn_x 	= road_end - car_width;
const int 			right_spawn_y   = road_y + road_height / 4 - car_height / 2;
const int 			slow_speed 		= 0;
const float 		slow_time 		= 5.0f;

#endif
