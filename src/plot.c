#include "common.h"
#include "plot.h"

void plot_line(SDL_Surface *surface, int x0, int y0, int x1, int y1) {
    x0 = px_max(0, px_min(479, x0));
    y0 = px_max(0, px_min(479, y0));
    x1 = px_max(0, px_min(479, x1));
    y1 = px_max(0, px_min(479, y1));
    uint32_t *pixels = (Uint32 *)surface->pixels;
    int pitch = surface->pitch / sizeof(uint32_t);

    int dx = SDL_abs(x1 - x0);
    int sx = x0 < x1 ? 1 : -1;
    int dy = -SDL_abs(y1 - y0);
    int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;

    while (true) {
        pixels[y0 * pitch + x0] = SDL_MapSurfaceRGBA(surface, 0xff, 0xff, 0xff, 0xff);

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
