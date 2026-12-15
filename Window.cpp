#include "Window.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_RESET "\x1b[0m"

#define TEXT_SIZE 20
#define RAIL_HEIGHT (TEXT_SIZE + 5)

Window::Window(SDL_Renderer* renderer, float x, float y, float w, float h, window_item rail_item1, window_item rail_item2, int window_id) {
	loc_x = x;
	loc_y = y;
	width = w;
	height = h;
	id = window_id;
	grabbed = 0;
	title_item = rail_item1;
	close_item = rail_item2;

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

	SDL_Log(ANSI_COLOR_GREEN "New '%s' window opened!" ANSI_COLOR_RESET, title_item.data.c_str());

	TTF_CloseFont(font);

}

void Window::draw(SDL_Renderer* renderer) {

	// Rendering both rectangles twice, so that floating-point bs doesn't happen
	SDL_FRect rail_rect = { loc_x, loc_y, width, RAIL_HEIGHT };
	SDL_FRect reverse_rail_rect = { loc_x + width, loc_y + RAIL_HEIGHT, -width, -RAIL_HEIGHT};
	SDL_FRect window_rect = { loc_x, loc_y, width, height };
	SDL_FRect reverse_window_rect = { loc_x + width, loc_y + height, -width, -height};

	if (height > 50) {
		
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
		SDL_RenderFillRect(renderer, &window_rect);
		SDL_RenderFillRect(renderer, &rail_rect);

		SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
		SDL_RenderRect(renderer, &window_rect);
		SDL_RenderRect(renderer, &reverse_window_rect);
		SDL_RenderRect(renderer, &rail_rect);
		SDL_RenderRect(renderer, &reverse_rail_rect);
	}

	// Loading font
	SDL_Color text_color = { 255, 255, 255, 255 };
	TTF_Font* font = TTF_OpenFont("ui/octin_spraypaint_a.ttf", TEXT_SIZE);
	if (!font) {
		SDL_Log(ANSI_COLOR_RED "Font couldn't be loaded, dumbass: %s" ANSI_COLOR_RESET, SDL_GetError());
		return;
	}

	SDL_FRect text_box;

	switch (title_item.item_type) { // Draw whatever the title_item is
		case LABEL:
			text_box = { loc_x, loc_y, title_item.texture_width, title_item.texture_height };
			SDL_RenderTexture(renderer, title_item.texture, NULL, &text_box);
			break;
		case BUTTON:
			text_box = { loc_x, loc_y, title_item.texture_width, title_item.texture_height };
			SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
			SDL_RenderFillRect(renderer, &text_box);
			SDL_RenderTexture(renderer, title_item.texture, NULL, &text_box);
			break;
	}

	switch (close_item.item_type) {	// Draw watever the close_item is
		case LABEL:
			text_box = { loc_x + width - close_item.texture_width - 10, loc_y, close_item.texture_width, close_item.texture_height };
			SDL_RenderTexture(renderer, close_item.texture, NULL, &text_box);
			break;
		
		case BUTTON:
			text_box = { loc_x + width - close_item.texture_width, loc_y, close_item.texture_width, close_item.texture_height };
			SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
			SDL_RenderFillRect(renderer, &text_box);
			SDL_RenderTexture(renderer, close_item.texture, NULL, &text_box);
			break;
	}

	for (int i = 0; i < items.size(); i++) { // Going thru window items and drawing them

		switch (items[i].item_type) {

		case LABEL:
			text_box = { loc_x, loc_y + RAIL_HEIGHT + i * TEXT_SIZE, items[i].texture_width, items[i].texture_height };
			SDL_RenderTexture(renderer, items[i].texture, NULL, &text_box);
			break;

		case BUTTON:
			text_box = { loc_x, loc_y + RAIL_HEIGHT + i * TEXT_SIZE, items[i].texture_width, items[i].texture_height};
			SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
			SDL_RenderFillRect(renderer, &text_box);

			SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
			SDL_RenderRect(renderer, &text_box);

			SDL_RenderTexture(renderer, items[i].texture, NULL, &text_box);
			break;

		}

	}
	
	TTF_CloseFont(font);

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

	}

	items.push_back(item); // Add finished item to item list
	SDL_Log(ANSI_COLOR_GREEN "New label item added to '%s' window!" ANSI_COLOR_RESET, title_item.data.c_str());

	if (width < item.texture_width) { // If text is wider than the window, resize the winodw
		width = item.texture_width + 10;
	}

	if (height < RAIL_HEIGHT + TEXT_SIZE * (items.size())) { // If text goes beyond the window, resize the window
		height = RAIL_HEIGHT + TEXT_SIZE * (items.size()) + 10;

	}

}

void Window::repos(float new_x, float new_y) { loc_x = new_x; loc_y = new_y; }
bool Window::is_mouse_over_rail(float mouse_x, float mouse_y) { // check if the mouse is over this window's rail
	return mouse_x >= loc_x && mouse_x <= loc_x + width && mouse_y >= loc_y && mouse_y <= loc_y + RAIL_HEIGHT;
}
bool Window::is_mouse_over_window(float mouse_x, float mouse_y) { // check if the mouse is over this window's body
	return mouse_x >= loc_x && mouse_x <= loc_x + width && mouse_y >= loc_y + RAIL_HEIGHT && mouse_y <= loc_y + height;
}
void Window::grab(float mouse_x, float mouse_y) {
	grabbed = 1;
	grabbed_offset_x = mouse_x - loc_x;
	grabbed_offset_y = mouse_y - loc_y;
	SDL_Log(ANSI_COLOR_GREEN "Guards! Seize window '%s'. ID: %d!" ANSI_COLOR_RESET, title_item.data.c_str(), id);
}
void Window::release() { 
	grabbed = 0;
	SDL_Log(ANSI_COLOR_GREEN "Release him!" ANSI_COLOR_RESET);
}
float Window::get_loc_x() { return loc_x; }
float Window::get_loc_y() { return loc_y; }
void Window::set_loc_x(float new_x) { loc_x = new_x; }
void Window::set_loc_y(float new_y) { loc_y = new_y; }
float Window::get_width() { return width; }
float Window::get_height() { return height; }

bool Window::is_grabbed() { return grabbed; }