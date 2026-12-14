#include "Window.h"
#include <SDL3/SDL.h>
#define RAIL_HEIGHT 25

Window::Window(float x, float y, float w, float h) {
	loc_x = x;
	loc_y = y;
	width = w;
	height = h;
}

void Window::draw(SDL_Renderer* renderer) {

	SDL_FRect rail_rect = { loc_x, loc_y, width, RAIL_HEIGHT };
	SDL_FRect reverse_rail_rect = { loc_x + width, loc_y + RAIL_HEIGHT, -width, -RAIL_HEIGHT};
	SDL_FRect window_rect = { loc_x, loc_y, width, height };
	SDL_FRect reverse_window_rect = { loc_x + width, loc_y + height, -width, -height};
	

	if (height > 50) {
		
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
		SDL_RenderFillRect(renderer, &window_rect);
		SDL_RenderFillRect(renderer, &reverse_window_rect);
		SDL_RenderFillRect(renderer, &rail_rect);
		SDL_RenderFillRect(renderer, &reverse_rail_rect);

		SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
		SDL_RenderRect(renderer, &window_rect);
		SDL_RenderRect(renderer, &reverse_window_rect);
		SDL_RenderRect(renderer, &rail_rect);
		SDL_RenderRect(renderer, &reverse_rail_rect);
	}

}