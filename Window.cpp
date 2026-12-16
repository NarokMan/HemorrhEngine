#include "Window.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_RESET "\x1b[0m"

#define TEXT_SIZE 20
#define RAIL_HEIGHT (TEXT_SIZE + 5)
#define LINE_SPACING 2

Window::Window(SDL_Renderer* renderer, float x, float y, window_item rail_item1, window_item rail_item2, int window_id) {
	loc_x = x;
	loc_y = y;
	width = 50;
	height = 50;
	id = window_id;
	grabbed = 0;
	title_item = rail_item1;
	close_item = rail_item2;
	ready_to_close = false;

	TTF_Font* font = TTF_OpenFont("ui/octin_spraypaint_a.ttf", TEXT_SIZE);
	if (!font) {
		SDL_Log(ANSI_COLOR_RED "Font couldn't be loaded, dumbass: %s" ANSI_COLOR_RESET, SDL_GetError());
		return;
	}

	SDL_Surface* temp_surface;

	switch (title_item.item_type) {

		case LABEL:

			temp_surface = TTF_RenderText_Blended(font, title_item.data.c_str(), title_item.data.size(), { 255, 255, 255, 255 });
			title_item.texture = SDL_CreateTextureFromSurface(renderer, temp_surface);
			SDL_DestroySurface(temp_surface);

			SDL_GetTextureSize(title_item.texture, &title_item.texture_width, &title_item.texture_height);
			break;

		case BUTTON:

			temp_surface = TTF_RenderText_Blended(font, title_item.data.c_str(), title_item.data.size(), { 255, 255, 255, 255 });
			title_item.texture = SDL_CreateTextureFromSurface(renderer, temp_surface);
			SDL_DestroySurface(temp_surface);

			SDL_GetTextureSize(title_item.texture, &title_item.texture_width, &title_item.texture_height);
			break;

	}
	title_item.pos_x = loc_x;
	title_item.pos_y = loc_y;


	switch (close_item.item_type) {

	case LABEL:

		temp_surface = TTF_RenderText_Blended(font, close_item.data.c_str(), close_item.data.size(), { 255, 255, 255, 255 });
		close_item.texture = SDL_CreateTextureFromSurface(renderer, temp_surface);
		SDL_DestroySurface(temp_surface);

		SDL_GetTextureSize(close_item.texture, &close_item.texture_width, &close_item.texture_height);
		break;

	case BUTTON:

		temp_surface = TTF_RenderText_Blended(font, close_item.data.c_str(), close_item.data.size(), { 255, 255, 255, 255 });
		close_item.texture = SDL_CreateTextureFromSurface(renderer, temp_surface);
		SDL_DestroySurface(temp_surface);

		SDL_GetTextureSize(close_item.texture, &close_item.texture_width, &close_item.texture_height);
		break;

	}
	close_item.pos_x = loc_x + width - close_item.texture_width;
	close_item.pos_y = loc_y;


	SDL_Log(ANSI_COLOR_GREEN "New '%s' window opened!" ANSI_COLOR_RESET, title_item.data.c_str());

	TTF_CloseFont(font);

}

void Window::draw(SDL_Renderer* renderer) {

	draw_outline(renderer);
	draw_item(renderer, title_item, loc_x, loc_y);
	draw_item(renderer, close_item, loc_x + width - close_item.texture_width, loc_y);

	float cumulative_y = loc_y;
	for (int i = 0; i < items.size(); i++) { // Going thru window items and drawing them
		draw_item(renderer, items[i], loc_x, cumulative_y + RAIL_HEIGHT);
		cumulative_y += items[i].texture_height + LINE_SPACING;
	}

}

void Window::add_item(SDL_Renderer* renderer, window_item item) { 
	
	SDL_Color text_color = { 255, 255, 255, 255 };
	TTF_Font* font = TTF_OpenFont("ui/octin_spraypaint_a.ttf", TEXT_SIZE);
	if (!font) {
		SDL_Log(ANSI_COLOR_RED "Font couldn't be loaded, dumbass: %s" ANSI_COLOR_RESET, SDL_GetError());
		return;
	}
	
	SDL_Surface* temp_surface;

	switch (item.item_type) {
	case LABEL:

		temp_surface = TTF_RenderText_Blended(font, item.data.c_str(), item.data.size(), text_color);
		item.texture = SDL_CreateTextureFromSurface(renderer, temp_surface);
		if (item.texture == NULL) {
			SDL_Log(ANSI_COLOR_RED "Texture couldn't be created, dumbass: %s" ANSI_COLOR_RESET, SDL_GetError());
			return;
		}

		SDL_DestroySurface(temp_surface);

		SDL_GetTextureSize(item.texture, &item.texture_width, &item.texture_height);

		break;

	case BUTTON:

		temp_surface = TTF_RenderText_Blended(font, item.data.c_str(), item.data.size(), text_color);
		item.texture = SDL_CreateTextureFromSurface(renderer, temp_surface);
		if (item.texture == NULL) {
			SDL_Log(ANSI_COLOR_RED "Texture couldn't be created, dumbass: %s" ANSI_COLOR_RESET, SDL_GetError());
			return;
		}

		SDL_DestroySurface(temp_surface);

		SDL_GetTextureSize(item.texture, &item.texture_width, &item.texture_height);

		break;
		
	case ENTRY:
		
		SDL_Surface* temp_surface = TTF_RenderText_Blended(font, item.data.c_str(), item.data.size(), { 0, 0, 0, 255 });
		item.texture = SDL_CreateTextureFromSurface(renderer, temp_surface);
		SDL_GetTextureSize(item.texture, &item.texture_width, &item.texture_height);
		
		break;

	}

	items.push_back(item); // Add finished item to item list
	SDL_Log(ANSI_COLOR_GREEN "New label item added to '%s' window!" ANSI_COLOR_RESET, title_item.data.c_str());

	if (width < item.texture_width) { // If text is wider than the window, resize the winodw
		width = item.texture_width + 10;
	}

	if (height < RAIL_HEIGHT + TEXT_SIZE * (items.size())) { // If text goes beyond the window, resize the window
		height = RAIL_HEIGHT + TEXT_SIZE * (items.size()) + 10;

	}

	update_item_coordinates();

	TTF_CloseFont(font);

}

void Window::draw_outline(SDL_Renderer* renderer) {

	SDL_FRect rail_rect = { loc_x, loc_y, width, RAIL_HEIGHT };
	SDL_FRect reverse_rail_rect = { loc_x + width, loc_y + RAIL_HEIGHT, -width, -RAIL_HEIGHT };
	SDL_FRect window_rect = { loc_x, loc_y, width, height };
	SDL_FRect reverse_window_rect = { loc_x + width, loc_y + height, -width, -height };

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(renderer, &window_rect);
	SDL_RenderFillRect(renderer, &rail_rect);

	SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderRect(renderer, &window_rect);
	SDL_RenderRect(renderer, &reverse_window_rect);
	SDL_RenderRect(renderer, &rail_rect);
	SDL_RenderRect(renderer, &reverse_rail_rect);

}
void Window::draw_item(SDL_Renderer* renderer, window_item item, float x, float y) {
	switch (item.item_type) {
	case LABEL:
		draw_label(renderer, item, x, y);
		break;
	case BUTTON:
		draw_button(renderer, item, x, y);
		break;
	case ENTRY:
		draw_entry(renderer, item, x, y);
		break;
	}
}
void Window::draw_label(SDL_Renderer* renderer, window_item item, float x, float y) {
	SDL_FRect label_box = { x, y, item.texture_width, item.texture_height };
	SDL_RenderTexture(renderer, item.texture, NULL, &label_box);
}
void Window::draw_button(SDL_Renderer* renderer, window_item item, float x, float y) {
	SDL_FRect button_box = { x, y, item.texture_width, item.texture_height };
	SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(renderer, &button_box);
	SDL_RenderTexture(renderer, item.texture, NULL, &button_box);
}
void Window::draw_entry(SDL_Renderer* renderer, window_item item, float x, float y) {
	
	// draw entry background
	SDL_FRect entry_box = {x, y, item.texture_width, item.texture_height};
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(renderer, &entry_box);
	
	SDL_FRect entry_content_box = {x, y, item.texture_width, item.texture_height};
	SDL_RenderTexture(renderer, item.texture, NULL, &entry_content_box);
	
}

void Window::update_entry_texture(SDL_Renderer* renderer, int item_index) {
	
	SDL_Color text_color = { 255, 255, 255, 255 };
	TTF_Font* font = TTF_OpenFont("ui/octin_spraypaint_a.ttf", TEXT_SIZE);
	if (!font) {
		SDL_Log(ANSI_COLOR_RED "Font couldn't be loaded, dumbass: %s" ANSI_COLOR_RESET, SDL_GetError());
		return;
	}
	
	SDL_Surface* temp_surface = TTF_RenderText_Blended(font, items[item_index].data.c_str(), items[item_index].data.size(), { 0, 0, 0, 255 });
	items[item_index].texture = SDL_CreateTextureFromSurface(renderer, temp_surface);
	SDL_GetTextureSize(items[item_index].texture, &items[item_index].texture_width, &items[item_index].texture_height);
	
	TTF_CloseFont(font);
	
}

void Window::repos(float new_x, float new_y) { loc_x = new_x; loc_y = new_y; }
bool Window::is_mouse_over_rail(float mouse_x, float mouse_y) { // check if the mouse is over this window's rail
	return mouse_x >= loc_x && mouse_x <= loc_x + width && mouse_y >= loc_y && mouse_y <= loc_y + RAIL_HEIGHT;
}
bool Window::is_mouse_over_window(float mouse_x, float mouse_y) { // check if the mouse is over this window's body
	return mouse_x >= loc_x && mouse_x <= loc_x + width && mouse_y >= loc_y + RAIL_HEIGHT && mouse_y <= loc_y + height;
}
bool Window::is_mouse_over_item(float mouse_x, float mouse_y, int item_index) { // check if the mouse is over an item
	if (item_index >= 0 && item_index < items.size()) {
		window_item item = items[item_index];
		return mouse_x >= item.pos_x && mouse_x <= item.pos_x + item.texture_width && mouse_y >= item.pos_y && mouse_y <= item.pos_y + item.texture_height;
	}
	else {
		if (item_index == -2) { // check if the mouse is over the title item
			return mouse_x >= title_item.pos_x && mouse_x <= title_item.pos_x + title_item.texture_width && mouse_y >= title_item.pos_y && mouse_y <= title_item.pos_y + title_item.texture_height;
		}
		else if (item_index == -1) { // check if the mouse is over the close item
			return mouse_x >= close_item.pos_x && mouse_x <= close_item.pos_x + close_item.texture_width && mouse_y >= close_item.pos_y && mouse_y <= close_item.pos_y + close_item.texture_height;
		}
	}
	SDL_Log("%f, %f", close_item.pos_x, close_item.pos_y);
	return false;
}
void Window::grab(float mouse_x, float mouse_y) {
	grabbed = 1;
	grabbed_offset_x = mouse_x - loc_x;
	grabbed_offset_y = mouse_y - loc_y;
	SDL_Log(ANSI_COLOR_GREEN "Guards! Seize window '%s'. ID: %d!" ANSI_COLOR_RESET, title_item.data.c_str(), id);
}
void Window::release() { 
	grabbed = 0;
	update_item_coordinates();
	SDL_Log(ANSI_COLOR_GREEN "Release him!" ANSI_COLOR_RESET);
}
float Window::get_loc_x() { return loc_x; }
float Window::get_loc_y() { return loc_y; }
void Window::set_loc_x(float new_x) { loc_x = new_x; }
void Window::set_loc_y(float new_y) { loc_y = new_y; }
float Window::get_width() { return width; }
float Window::get_height() { return height; }

void Window::update_item_coordinates() {
	float cumulative_y = loc_y;
	for (int i = 0; i < items.size(); i++) {
		items[i].pos_x = loc_x;
		items[i].pos_y = cumulative_y + RAIL_HEIGHT;
		cumulative_y += items[i].texture_height + LINE_SPACING;
	}

	if (height != cumulative_y - loc_y + RAIL_HEIGHT)
		height = cumulative_y - loc_y + RAIL_HEIGHT;

	title_item.pos_x = loc_x;
	title_item.pos_y = loc_y;
	close_item.pos_x = loc_x + width - close_item.texture_width;
	close_item.pos_y = loc_y;
	SDL_Log(ANSI_COLOR_GREEN "Item coordinates updated for window %d." ANSI_COLOR_RESET, id);
}

void Window::perform_button_action(int item_index) {

	if (item_index >= 0 && item_index < items.size()) {

		switch (items[item_index].action) {

		case CLOSE_WINDOW:
			ready_to_close = true;

			SDL_Log(ANSI_COLOR_GREEN "'%s' clicked on window '%s'(%d). This button should close the window." ANSI_COLOR_RESET, items[item_index].data.c_str(), title_item.data.c_str(), id);

			break;

		}

	}
	else if (item_index == -1) {

		switch (close_item.action) {

		case CLOSE_WINDOW:
			ready_to_close = true;

			SDL_Log(ANSI_COLOR_GREEN "'%s' clicked on window '%s'(%d). This button should close the window." ANSI_COLOR_RESET, close_item.data.c_str(), title_item.data.c_str(), id);

			break;

		}

	}
	else if (item_index == -2) {

		switch (title_item.action) {

		case CLOSE_WINDOW:
			ready_to_close = true;

			SDL_Log(ANSI_COLOR_GREEN "'%s' clicked on window '%s'(%d). This button should close the window." ANSI_COLOR_RESET, title_item.data.c_str(), title_item.data.c_str(), id);

			break;

		}

	}

}

bool Window::is_grabbed() { return grabbed; }

void Window::destroy_textures() {

	SDL_DestroyTexture(title_item.texture);
	SDL_DestroyTexture(close_item.texture);

	for (int i = 0; i < items.size(); i++)
		SDL_DestroyTexture(items[i].texture);

}
