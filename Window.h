#pragma once
#include <SDL3/SDL.h>
#include <string>
#include <vector>

enum window_item_type {

	LABEL = 1,
	BUTTON = 2,
	ENTRY = 3

};

enum button_action {

	CLOSE_WINDOW = 1,
	APPLY = 2

};

struct window_item {

	window_item_type item_type;
	std::string	data;
	
	button_action action; // only used if item_type is BUTTON
	
	SDL_Texture* texture;

	float pos_x;
	float pos_y;
	float texture_width;
	float texture_height;

};

class Window
{

public:

	Window(SDL_Renderer* renderer, float x, float y, window_item rail_item1, window_item rail_item2, int window_id);
	void add_item(SDL_Renderer* renderer, window_item item);
	void draw(SDL_Renderer* renderer);
	void repos(float new_x, float new_y);

	bool is_mouse_over_window(float mouse_x, float mouse_y);
	bool is_mouse_over_rail(float mouse_x, float mouse_y);
	bool is_mouse_over_item(float mouse_x, float mouse_y, int item_index);
	void grab(float mouse_x, float mouse_y);
	void release();
	bool is_grabbed();

	float get_loc_x();
	float get_loc_y();
	float get_width();
	float get_height();

	void set_loc_x(float new_x);
	void set_loc_y(float new_y);

	void update_entry_texture(SDL_Renderer* renderer, int item_index);
	void update_item_coordinates();
	void perform_button_action(int item_index);

	void destroy_textures();

	float grabbed_offset_x;
	float grabbed_offset_y;

	int id;
	std::vector<window_item> items;

	window_item title_item;
	window_item close_item;

	bool ready_to_close;

private:

	void draw_outline(SDL_Renderer* renderer);
	void draw_item(SDL_Renderer* renderer, window_item item, float x, float y);
	void draw_label(SDL_Renderer* renderer, window_item item, float x, float y);
	void draw_button(SDL_Renderer* renderer, window_item item, float x, float y);
	void draw_entry(SDL_Renderer* renderer, window_item item, float x, float y);

	float loc_x, loc_y;
	float width, height;

	int grabbed;

};
