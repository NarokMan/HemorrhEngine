#pragma once
#include <SDL3/SDL.h>
#include <string>
#include <vector>

enum window_item_type {

	LABEL = 1

};

struct window_item {

	window_item_type item_type;
	std::string	data;

};

class Window
{

public:

	Window(float x, float y, float w, float h, std::string title);
	void add_item(window_item item);
	void draw(SDL_Renderer* renderer);
	void resize(float new_width, float new_height);

private:

	float loc_x, loc_y;
	float width, height;
	std::string title_label;
	std::vector<window_item> items;

};