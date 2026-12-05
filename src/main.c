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

    SDL_ClearSurface(surface, 0, 0, 0, 255);
    plot_box(surface, 0, 0, INNER_WINDOW_SIZE, INNER_WINDOW_SIZE);

    ship_update(&app.ship);

#if 0
    {
        SDL_Time t = 0;
        SDL_GetCurrentTime(&t);
        float ft = (float)(t/10000000 % 628) / 100.0f;
        float fx = SDL_cosf(ft);
        float fy = SDL_sinf(ft);
        plot_ship(surface, &(ship_Ship) { 200, 200, fx, fy });
    }
#else
    ship_draw(&app.ship, surface);
#endif

    SDL_UpdateWindowSurface(app.window);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
}
