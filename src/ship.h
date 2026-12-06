#include <SDL3/SDL.h>

typedef struct {
    /* center of mass of the ship; point around which it rotates */
    float x, y;

    /* fx and fy here represent the forward vector for the ship */
    float fx, fy;

    struct {
        /* f is rotational, p is positional */
        float p, f;
    } velocity;

    uint32_t bullet_t; /* timedown until can shoot again */
} ship_Ship;

SDL_AppResult ship_event(ship_Ship *ship, SDL_Event *event);
void ship_draw(ship_Ship *ship, SDL_Surface *surface);
void ship_update(ship_Ship *ship);
void ship_init(void);

/* returns true if destroyed */
bool ship_collide(ship_Ship *ship);
