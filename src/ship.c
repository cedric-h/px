#include "common.h"
#include "ship.h"
#include "plot.h"
#include "bullet.h"

static struct {
    bool go_left, go_right, go_forward, go_back;
} ship_state = {0};

void ship_init(void) {
    memset(&ship_state, 0, sizeof(ship_state));
}

void ship_draw(ship_Ship *ship, SDL_Surface *surface) {
    float fx =  ship->fx, fy =  ship->fy; /* ship forward */
    float lx = -ship->fy, ly =  ship->fx; /* ship left */
    float rx =  ship->fy, ry = -ship->fx; /* ship right */

    float w = 10.0f;
    float h =  7.0f;

    float lwingx = ship->x + lx*w - fx*h;
    float lwingy = ship->y + ly*w - fy*h;
    float rwingx = ship->x + rx*w - fx*h;
    float rwingy = ship->y + ry*w - fy*h;

    float backx = ship->x - fx*3.0f;
    float backy = ship->y - fy*3.0f;

    float frontx = ship->x + fx*17.0f;
    float fronty = ship->y + fy*17.0f;

    plot_line(surface, frontx, fronty, lwingx, lwingy);
    plot_line(surface,  backx,  backy, lwingx, lwingy);

    plot_line(surface, frontx, fronty, rwingx, rwingy);
    plot_line(surface,  backx,  backy, rwingx, rwingy);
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

                case SDLK_SPACE: {
                    if (ship->bullet_t != 0) break;

                    ship->bullet_t = 100;

                    bullet_shoot((bullet_Bullet) {
                        .fx = ship->fx,
                        .fy = ship->fy,
                        .f = ship->velocity.p + 1.4,
                        .x = ship->x + ship->fx*15,
                        .y = ship->y + ship->fy*15,
                        .t = 1400,
                    });

                    ship->velocity.p -= 0.5f;
                } break;
            }
        } break;
    }

    return SDL_APP_CONTINUE;
}

void ship_update(ship_Ship *ship) {
    if (ship->bullet_t) ship->bullet_t--;

    /* rotation */
    {
        if (ship_state.go_right) ship->velocity.f -= 0.000035;
        if (ship_state.go_left ) ship->velocity.f += 0.000035;
        ship->velocity.f = SDL_copysignf(
            px_min(0.02, SDL_fabsf(ship->velocity.f)),
            ship->velocity.f
        );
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
        ship->velocity.p = SDL_copysignf(
            px_min(2, SDL_fabsf(ship->velocity.p)),
            ship->velocity.p
        );
        ship->x += ship->fx * ship->velocity.p;
        ship->y += ship->fy * ship->velocity.p;
        ship->x = px_wrapscreenf(ship->x);
        ship->y = px_wrapscreenf(ship->y);
    }
}

bool ship_collide(ship_Ship *ship) {
    return true;
}
