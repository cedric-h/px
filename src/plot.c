#include "common.h"
#include "plot.h"

static struct {
    uint8_t brightness;
} plot_state = { 255 };

void plot_set_brightness(uint8_t b) {
    plot_state.brightness = b;
}

void plot_line(SDL_Surface *surface, float _x0, float _y0, float _x1, float _y1) {
    int x0 = SDL_roundf(_x0), x1 = SDL_roundf(_x1);
    int y0 = SDL_roundf(_y0), y1 = SDL_roundf(_y1);
    uint32_t *pixels = (Uint32 *)surface->pixels;
    int pitch = surface->pitch / sizeof(uint32_t);

    int dx = SDL_abs(x1 - x0);
    int sx = x0 < x1 ? 1 : -1;
    int dy = -SDL_abs(y1 - y0);
    int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;

    while (true) {
        pixels[px_wrapscreen(y0) * pitch + px_wrapscreen(x0)] =
            SDL_MapSurfaceRGBA(
                surface,
                plot_state.brightness,
                plot_state.brightness,
                plot_state.brightness,
                0xff
            );

        int e2 = 2 * error;
        if (e2 >= dy) {
            if (x0 == x1) break;
            error += dy;
            x0 += sx;
        } else if (e2 <= dx) {
            if (y0 == y1) break;
            error += dx;
            y0 += sy;
        }
    }
}

void plot_box(SDL_Surface *surface, int min_x, int min_y, int max_x, int max_y) {
    plot_line(surface, min_x, min_y, min_x, max_x);
    plot_line(surface, min_x, min_y, max_x, min_y);
    plot_line(surface, max_x, max_y, min_x, max_y);
    plot_line(surface, max_x, max_y, max_x, min_y);
}

void plot_clear(SDL_Surface *surface) {
#if 0
    SDL_ClearSurface(surface, 0, 0, 0, 255);
#else
    {
        Uint32 *pixels = (Uint32 *)surface->pixels;
        int pitch = surface->pitch / sizeof(Uint32);

        /* draw grid */
        for (int y = 0; y < ps_INNER_WINDOW_SIZE; y++) {
            for (int x = 0; x < ps_INNER_WINDOW_SIZE; x++) {

                int sub = 1;
                uint8_t r = pixels[y * pitch + x] & 0xFF;
                r = (r < sub) ? 0 : r - sub;

                pixels[y * pitch + x] = SDL_MapSurfaceRGBA(surface, r, r, r, 0xFF);
            }
        }
    }
#endif
    plot_box(surface, 0, 0, ps_INNER_WINDOW_SIZE, ps_INNER_WINDOW_SIZE);
}
