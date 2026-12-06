#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#define OS_WINDOW_SIZE    481
#define INNER_WINDOW_SIZE 480

#include "common.h"
#include "plot.h"
#include "ship.h"

static struct {
    SDL_Window *window;
    ship_Ship ship;
} app = {
    .window = NULL,
    .ship = { 200, 200, 0, -1, .velocity={0} }
};

SDL_HitTestResult hit_test(SDL_Window *win, const SDL_Point *area, void *data) {
    return SDL_HITTEST_DRAGGABLE;
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    SDL_SetAppMetadata("px", "1.0", "com.problemchild.px");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    app.window = SDL_CreateWindow(
        "px", OS_WINDOW_SIZE, OS_WINDOW_SIZE,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_BORDERLESS | SDL_WINDOW_TRANSPARENT
    );
    if (app.window == NULL) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_SetWindowHitTest(app.window, hit_test, NULL)) {
        SDL_Log("Couldn't set hit test: %s", SDL_GetError());
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    switch (event->type) {
        case SDL_EVENT_QUIT: {
            return SDL_APP_SUCCESS;
        } break;
    }
    ship_event(&app.ship, event);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    SDL_Surface *surface = SDL_GetWindowSurface(app.window);
    if (surface == NULL) {
        SDL_Log("Couldn't get framebuffer surface: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

#if 1
    SDL_ClearSurface(surface, 0, 0, 0, 255);
#else
    {
        Uint32 *pixels = (Uint32 *)surface->pixels;
        int pitch = surface->pitch / sizeof(Uint32);

        /* draw grid */
        for (int y = 0; y < INNER_WINDOW_SIZE; y++) {
            for (int x = 0; x < INNER_WINDOW_SIZE; x++) {

                int sub = 1;
                uint8_t r = pixels[y * pitch + x] & 0xFF;
                r = (r < sub) ? 0 : r - sub;

                pixels[y * pitch + x] = SDL_MapSurfaceRGBA(surface, r, r, r, 0xFF);
            }
        }
    }
#endif
    plot_box(surface, 0, 0, INNER_WINDOW_SIZE, INNER_WINDOW_SIZE);

    ship_update(&app.ship);

    ship_draw(&app.ship, surface);

    SDL_UpdateWindowSurface(app.window);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
}
