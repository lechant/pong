/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

by Jeffery Myers is marked with CC0 1.0. To view a copy of this license, visit https://creativecommons.org/publicdomain/zero/1.0/

*/

#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "raylib.h"

#include "resource_dir.h"	// utility header for SearchAndSetResourceDir

float clamp(float val, float min, float max){
	if(val < min){
		return min;
	}else if(val > max){
		return max;
	}else{
		return val;
	}
}

float get_rand_float(float min, float max){
	float rand_val = (float)rand() / RAND_MAX;

	return min + (max - min) * rand_val;
}

Vector2 get_rect_center(Vector2 rect, Vector2 pos){
	Vector2 center;

	center.x = pos.x + rect.x / 2.0f;
	center.y = pos.y + rect.y / 2.0f;

	return center;
} 

int main ()
{
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	int window_x = 300, window_y = 450;
	int wabbit_x = 400, wabbit_y = 200;
	// int batter_x = 0, batter_y = 0;
	float speed = 150;

	Vector2 batter_size = {80, 10};
	Vector2 batter_pos = {
		window_x / 2 - batter_size.x / 2,
		window_y - batter_size.y
	};

	Vector2 enemy_batter_pos = {
		window_x / 2 - batter_size.x / 2,
		0
	};

	float pong_speed = 300;
	// float pong_speed_increment = 5;
	bool pong_collision_immunity = false;
	float max_bounce_angle = 35;
	Vector2 pong_size = {10 , 10};
	Vector2 pong_pos = {100, 10};
	Vector2 pong_veloc = {
		get_rand_float(10.0f, 55.0f),
		pong_speed
	};

	float enemy_pong_track_lag = 0.2f;
	float cummulative_delta = 0.0f;
	Vector2 enemy_pong_track_pos = {
		pong_pos.x,
		pong_pos.y
	};

	// Create the window and OpenGL context
	InitWindow(window_x, window_y, "Pong");

	// Utility function from resource_dir.h to find the resources folder and set it as the current working directory so we can load from it
	SearchAndSetResourceDir("resources");

	SetTargetFPS(60);
	
	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		// drawing
		BeginDrawing();

		float delta = GetFrameTime();

		// Setup the back buffer for drawing (clear color and depth buffers)
		ClearBackground(WHITE);

		int movement = speed * delta;

		if(IsKeyDown(KEY_A)){
			batter_pos.x = clamp(batter_pos.x - speed * delta, 0.00f, window_x - batter_size.x);
		}

		if(IsKeyDown(KEY_D)){
			batter_pos.x = clamp(batter_pos.x + speed * delta, 0.00f, window_x - batter_size.x);
		}

		pong_pos.x = clamp(pong_pos.x + pong_veloc.x * delta, 0, window_x - pong_size.x);
		pong_pos.y = clamp(pong_pos.y + pong_veloc.y * delta, 0, window_y - pong_size.y);

		bool is_hit_left = (pong_pos.x <= 0);
		bool is_hit_right = (pong_pos.x >= window_x - pong_size.x);
		bool is_hit_top = (pong_pos.y <= 0);
		bool is_hit_bot = (pong_pos.y >= window_y - pong_size.y);

		Rectangle batter_rec = {batter_pos.x, batter_pos.y, batter_size.x, batter_size.y};
		Rectangle enemy_batter_rec = {enemy_batter_pos.x, enemy_batter_pos.y, batter_size.x, batter_size.y};
		Rectangle pong_rec = {pong_pos.x, pong_pos.y, pong_size.x, pong_size.y};

		bool is_batter_hit = CheckCollisionRecs(batter_rec, pong_rec);
		bool is_enemy_batter_hit = CheckCollisionRecs(enemy_batter_rec, pong_rec);

		Vector2 pong_center = get_rect_center(pong_size, pong_pos);
		Vector2 enemy_batter_center = get_rect_center(batter_size, enemy_batter_pos);

		//enemy ai
		Vector2 enemy_pong_track_center = get_rect_center(pong_size, enemy_pong_track_pos);

		cummulative_delta += delta;

		if(cummulative_delta >= enemy_pong_track_lag){
			cummulative_delta = 0.0f;

			enemy_pong_track_pos.x = pong_pos.x;
			enemy_pong_track_pos.y = pong_pos.y;
		}
		
		// float enemy_pong_track 
		float enemy_batter_mov_direction = enemy_pong_track_pos.x - enemy_batter_center.x;

		//only move when batter needs to chase pong
		if(fabs(enemy_batter_mov_direction) >= speed * delta){
			//introduce a bit of imprecision
			if(enemy_batter_mov_direction < -0.0f){
				enemy_batter_pos.x = clamp(enemy_batter_pos.x - speed * delta, 0.00f, window_x - batter_size.x);
			}else if(enemy_batter_mov_direction > 0.0f){
				enemy_batter_pos.x = clamp(enemy_batter_pos.x + speed * delta, 0.00f, window_x - batter_size.x);
			}
		}

		if ((is_enemy_batter_hit || is_batter_hit) && !pong_collision_immunity){
			pong_collision_immunity = true;

			Vector2 batter_center;
			float deflection_direction = 0.0f;

			if(is_batter_hit){
				batter_center = get_rect_center(batter_size, batter_pos);
				deflection_direction = -1.0f;
			}else if(is_enemy_batter_hit){
				batter_center = enemy_batter_center;
				deflection_direction = 1.0f;
			}

			float pong_to_batter_center_diff = (float)batter_center.x - pong_center.x;
			float deflection_degree = 90 - (pong_to_batter_center_diff / (batter_size.x / 2.0f)) * max_bounce_angle;

			pong_veloc.x = pong_speed * cos(deflection_degree * DEG2RAD) * deflection_direction;
			pong_veloc.y = pong_speed * sin(deflection_degree * DEG2RAD) * deflection_direction;
		}else{
			pong_collision_immunity = false;
		}

		if(is_hit_left || is_hit_right){
			pong_veloc.x = pong_veloc.x * -1;
		}

		if(is_hit_top || is_hit_bot){
			pong_veloc.y = pong_veloc.y * -1;
		}

		DrawRectangleV(batter_pos, batter_size, GREEN);
		DrawRectangleV(enemy_batter_pos, batter_size, RED);
		DrawRectangleV(pong_pos, pong_size, BLUE);
		
		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();
	}

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}