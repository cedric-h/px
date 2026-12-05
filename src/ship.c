#include "common.h"
#include "ship.h"
#include "plot.h"

static struct {
    bool go_left, go_right, go_forward, go_back;
} ship_state = {0};

void ship_draw(ship_Ship *ship, SDL_Surface *surface) {
    float fx =  ship->fx, fy =  ship->fy; /* ship forward */
    float lx = -ship->fy, ly =  ship->fx; /* ship left */
    float rx =  ship->fy, ry = -ship->fx; /* ship right */

    float w = 10.0f;
    float h = 15.0f;

    float lwingx = ship->x + lx*w - fx*h;
    float lwingy = ship->y + ly*w - fy*h;
    float rwingx = ship->x + rx*w - fx*h;
    float rwingy = ship->y + ry*w - fy*h;

    float backx = ship->x - fx*12.0f;
    float backy = ship->y - fy*12.0f;

    plot_line(surface, ship->x, ship->y, lwingx, lwingy);
    plot_line(surface,   backx,   backy, lwingx, lwingy);

    plot_line(surface, ship->x, ship->y, rwingx, rwingy);
    plot_line(surface,   backx,   backy, rwingx, rwingy);
}

SDL_AppResult ship_event(ship_Ship *ship, SDL_Event *event) {
    switch (event->type) {
        case SDL_EVENT_KEY_UP:
        case SDL_EVENT_KEY_DOWN: {
            bool down = event->type == SDL_EVENT_KEY_DOWN;

            switch (event->key.key) {
                case SDLK_D: ship_state.go_right   = down; break;
                case SDLK_A: ship_state.go_left    = down; break;
                case SDLK_W: ship_state.go_forward = down; break;
                case SDLK_S: ship_state.go_back    = down; break;
            }
        } break;
    }

    return SDL_APP_CONTINUE;
}

void ship_update(ship_Ship *ship) {
    /* rotation */
    {
        if (ship_state.go_right) ship->velocity.f += 0.00002;
        if (ship_state.go_left ) ship->velocity.f -= 0.00002;
        ship->fx +=  ship->fy*ship->velocity.f;
        ship->fy += -ship->fx*ship->velocity.f;
        float len = SDL_sqrtf(ship->fx*ship->fx + ship->fy*ship->fy);
        ship->fx /= len;
        ship->fy /= len;
    }

    /* position */
    {
        if (ship_state.go_forward) ship->velocity.p += 0.002;
        if (ship_state.go_back   ) ship->velocity.p -= 0.002;
        ship->x += ship->fx * ship->velocity.p;
        ship->y += ship->fy * ship->velocity.p;
        ship->x = px_wrapf(ship->x, 479);
        ship->y = px_wrapf(ship->y, 479);
    }
}
