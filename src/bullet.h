#include <SDL3/SDL.h>

typedef struct {
    uint32_t t;
    float x, y, fx, fy, f; /* fx*fx + fy*fy = 1 */
} bullet_Bullet;

void bullet_init(void);
void bullet_update(void);
void bullet_draw(SDL_Surface *surface);
void bullet_shoot(bullet_Bullet bullet);

bullet_Bullet *bullet_at(float x, float y, float r);
void bullet_collide(bullet_Bullet *b);
