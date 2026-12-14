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
	SDL_Texture* texture;
	float texture_width;
	float texture_height;

};

class Window
{

public:

	Window(SDL_Renderer* renderer, float x, float y, float w, float h, std::string title);
	void add_item(SDL_Renderer* renderer, window_item item);
	void draw(SDL_Renderer* renderer);
	void repos(float new_x, float new_y);

	bool is_mouse_over(float mouse_x, float mouse_y);
	void grab(float mouse_x, float mouse_y);
	void release();
	bool is_grabbed() { return grabbed; }

	float grabbed_offset_x;
	float grabbed_offset_y;

private:

	float loc_x, loc_y;
	float width, height;

	std::string title_label;
	SDL_Texture* title_texture;
	float title_width;
	float title_height;

	int grabbed;

	std::vector<window_item> items;

};