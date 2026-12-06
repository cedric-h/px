#include <SDL3/SDL.h>

void plot_line(SDL_Surface *surface, float x0, float y0, float x1, float y1);
void plot_box(SDL_Surface *surface, int min_x, int min_y, int max_x, int max_y);
void plot_set_brightness(uint8_t brightness);

void plot_clear(SDL_Surface *surface);
