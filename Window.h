#pragma once
#include <SDL3/SDL.h>

class Window
{

public:
	Window(float x, float y, float w, float h);
	void draw(SDL_Renderer* renderer);

	float loc_x, loc_y;
	float width, height;

};