#include "common.h"
#include "plot.h"

static uint8_t linear_to_srgb(float x) {
#if 1
    float srgb = (x <= 0.0031308f)
        ? 12.92f * x
        : 1.055f * SDL_powf(x, 1.0f / 2.4f) - 0.055f;

    return (uint8_t)SDL_roundf(srgb * 255.0f);
#else
    return (uint8_t)SDL_roundf(x * 255.0f);
#endif
}

static void plot_px(SDL_Surface *surface, int x, int y, float brightness) {
    uint32_t *pixels = (Uint32 *)surface->pixels;
    int pitch = surface->pitch / sizeof(uint32_t);

    int v = linear_to_srgb(brightness);
    pixels[y * pitch + x] = SDL_MapSurfaceRGBA(surface, v, v, v, 0xff);
}

// fractional part of x
static float fpart(float x) {
    return x - SDL_floorf(x);
}

static float rfpart(float x) {
    return 1 - fpart(x);
}

void plot_line(SDL_Surface *s, float x0, float y0, float x1, float y1) {
    bool steep = SDL_fabsf(y1 - y0) > SDL_fabsf(x1 - x0);

    if (steep) {
        float tmp;
        tmp = x0; x0 = y0; y0 = tmp;
        tmp = x1; x1 = y1; y1 = tmp;
    }

    if (x0 > x1) {
        float tmp;
        tmp = x0; x0 = x1; x1 = tmp;
        tmp = y0; y0 = y1; y1 = tmp;
    }

    float dx = x1 - x0;
    float dy = y1 - y0;

    float gradient = dy / dx;

    /* handle first endpoint */
    float xend = SDL_roundf(x0);
    float yend = y0 + gradient * (xend - x0);
    float xgap = rfpart(x0 + 0.5f);
    int xpxl1 = xend;
    int ypxl1 = SDL_floorf(yend);
    if (steep) {
        plot_px(s, ypxl1,   xpxl1, rfpart(yend) * xgap);
        plot_px(s, ypxl1+1, xpxl1,  fpart(yend) * xgap);
    } else {
        plot_px(s, xpxl1, ypxl1  , rfpart(yend) * xgap);
        plot_px(s, xpxl1, ypxl1+1,  fpart(yend) * xgap);
    }
    float intery = yend + gradient;

    // handle second endpoint
    xend = SDL_roundf(x1);
    yend = y1 + gradient * (xend - x1);
    xgap = fpart(x1 + 0.5f);
    int xpxl2 = xend;
    int ypxl2 = SDL_floorf(yend);
    if (steep) {
        plot_px(s, ypxl2  , xpxl2, rfpart(yend) * xgap);
        plot_px(s, ypxl2+1, xpxl2,  fpart(yend) * xgap);
    } else {
        plot_px(s, xpxl2, ypxl2,  rfpart(yend) * xgap);
        plot_px(s, xpxl2, ypxl2+1, fpart(yend) * xgap);
    }

    if (steep) {
        for (int x = xpxl1 + 1; x <= (xpxl2 - 1); x++) {
            plot_px(s, SDL_floorf(intery)  , x, rfpart(intery));
            plot_px(s, SDL_floorf(intery)+1, x,  fpart(intery));
            intery = intery + gradient;
        }
    } else {
        for (int x = xpxl1 + 1; x <= (xpxl2 - 1); x++) {
            plot_px(s, x, SDL_floorf(intery),  rfpart(intery));
            plot_px(s, x, SDL_floorf(intery)+1, fpart(intery));
            intery = intery + gradient;
        }
    }
}

void plot_box(SDL_Surface *surface, float min_x, float min_y, float max_x, float max_y) {
    plot_line(surface, min_x, min_y, min_x, max_x);
    plot_line(surface, min_x, min_y, max_x, min_y);
    plot_line(surface, max_x, max_y, min_x, max_y);
    plot_line(surface, max_x, max_y, max_x, min_y);
}
