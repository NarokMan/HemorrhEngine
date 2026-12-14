#include "Window.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_RESET "\x1b[0m"

#define TEXT_SIZE 20
#define RAIL_HEIGHT (TEXT_SIZE + 5)

Window::Window(float x, float y, float w, float h, std::string title) {
	loc_x = x;
	loc_y = y;
	width = w;
	height = h;
	title_label = title;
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

	SDL_Surface* temp_surface;
	SDL_Texture* temp_texture;
	float text_x, text_y, text_w, text_h;
	SDL_FRect text_box;

	temp_surface = TTF_RenderText_Blended(font, title_label.c_str(), title_label.size(), text_color);
	temp_texture = SDL_CreateTextureFromSurface(renderer, temp_surface);
	SDL_GetTextureSize(temp_texture, &text_w, &text_h);
	text_x = loc_x;
	text_y = loc_y;
	text_box = { text_x, text_y, text_w, text_h };
	SDL_RenderTexture(renderer, temp_texture, NULL, &text_box);
	SDL_DestroySurface(temp_surface);
	SDL_DestroyTexture(temp_texture);

	for (int i = 0; i < items.size(); i++) { // Going thru window items and drawing them

		switch (items[i].item_type) {

		case LABEL:

			// Generate the label texture and find its size
			temp_surface = TTF_RenderText_Blended(font, items[i].data.c_str(), items[i].data.size(), text_color);
			temp_texture = SDL_CreateTextureFromSurface(renderer, temp_surface);
			SDL_GetTextureSize(temp_texture, &text_w, &text_h);

			if (width < text_w) { // If text is wider than the window, resize the winodw
				width = text_w + 10;
			}

			if (height < RAIL_HEIGHT + TEXT_SIZE * (i + 1)) { // If text is taller than the window, resize the window
				height = RAIL_HEIGHT + TEXT_SIZE * (i + 1) + 10;
			}

			text_x = loc_x;
			text_y = loc_y + RAIL_HEIGHT + i * TEXT_SIZE;
			text_box = { text_x, text_y, text_w, text_h };
			SDL_RenderTexture(renderer, temp_texture, NULL, &text_box);
			SDL_DestroySurface(temp_surface);
			SDL_DestroyTexture(temp_texture);
			break;

		}

	}
	
	TTF_CloseFont(font);

}

void Window::add_item(window_item item) { items.push_back(item); }
void Window::resize(float new_width, float new_height) { width = new_width; height = new_height; }