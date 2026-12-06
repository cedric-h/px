#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "common.h"
#include "plot.h"
#include "roid.h"
#include "ship.h"
#include "bullet.h"

static struct {
    SDL_Window *window;
    ship_Ship ship;
    bool player_alive;
} app = {0};

static void app_init(void) {
    roid_init();
    bullet_init();
    ship_init();
    app.ship = (ship_Ship) { 200, 200, 0, -1, .velocity={0} };
    app.player_alive = true;
}

SDL_HitTestResult hit_test(SDL_Window *win, const SDL_Point *area, void *data) {
    return SDL_HITTEST_DRAGGABLE;
}

SDL_AppResult SDL_AppInit(void **_appstate, int argc, char *argv[]) {
    SDL_SetAppMetadata("px", "1.0", "com.problemchild.px");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    app.window = SDL_CreateWindow(
        "px", ps_OS_WINDOW_SIZE, ps_OS_WINDOW_SIZE,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_BORDERLESS | SDL_WINDOW_TRANSPARENT
    );
    if (app.window == NULL) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_SetWindowHitTest(app.window, hit_test, NULL)) {
        SDL_Log("Couldn't set hit test: %s", SDL_GetError());
    }

    app_init();

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *_appstate, SDL_Event *event) {
    switch (event->type) {
        case SDL_EVENT_QUIT: {
            return SDL_APP_SUCCESS;
        } break;
    }

    if (app.player_alive)
        ship_event(&app.ship, event);
    else
        if (event->type == SDL_EVENT_KEY_DOWN)
            if (event->key.key == SDLK_RETURN)
                app_init();

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *_appstate) {
    SDL_Surface *surface = SDL_GetWindowSurface(app.window);
    if (surface == NULL) {
        SDL_Log("Couldn't get framebuffer surface: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    /* update */
    {
        bullet_update();
        roid_update();

        bullet_Bullet *b;

        for (roid_Iter i = {0}; roid_iter(&i);) {
            if (b = bullet_at(i.roid->x, i.roid->y, i.roid->r), !b)
                continue;
            bullet_collide(b);
            roid_shot(i.roid);
        }

        if (app.player_alive) {
            ship_update(&app.ship);

            /* player ship vs. bullet collision */
            if (b = bullet_at(app.ship.x, app.ship.y, 10), b) {
                bullet_collide(b);
                if (ship_collide(&app.ship))
                    app.player_alive = false;
            }

            /* player vs. roid collision */
            roid_Roid *roid = NULL;
            if (roid = roid_at(app.ship.x, app.ship.y, 10), roid) {
                roid_shot(roid);
                if (ship_collide(&app.ship))
                    app.player_alive = false;
            }
        }
    }

    /* draw */
    {
        plot_clear(surface);
        bullet_draw(surface);
        roid_draw(surface);

        if (app.player_alive)
            ship_draw(&app.ship, surface);
    }

    SDL_UpdateWindowSurface(app.window);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *_appstate, SDL_AppResult result) {
}
