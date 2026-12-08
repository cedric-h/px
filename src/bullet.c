#include "bullet.h"
#include "plot.h"
#include "common.h"

#define bullets_MAX 256

static struct {
    bullet_Bullet pool[bullets_MAX];
} bullet_state = {0};

void bullet_init(void) {
    memset(&bullet_state, 0, sizeof(bullet_state));
}

void bullet_update(void) {
    for (int i = 0; i < bullets_MAX; i++) {
        bullet_Bullet *b = bullet_state.pool + i;
        if (b->t < 1) continue;
        b->t--;
        b->x += b->fx*b->f;
        b->y += b->fy*b->f;
        b->x = px_wrapscreenf(b->x);
        b->y = px_wrapscreenf(b->y);
    }
}

void bullet_draw(SDL_Surface *s) {
    for (int i = 0; i < bullets_MAX; i++) {
        bullet_Bullet *b = bullet_state.pool + i;
        if (b->t < 1) continue;

        float fx =  b->fx, fy =  b->fy; /* forward */
        float lx = -b->fy, ly =  b->fx; /* left */
        float rx =  b->fy, ry = -b->fx; /* right */

        float front = 5;
        float back  = 5;
        float side  = 5;

        float tipx   = b->x + fx*front, tipy = b->y + fy*front;
        float lsidex = b->x - fx*back + lx*side, lsidey = b->y - fy*back + ly*side;
        float rsidex = b->x - fx*back + rx*side, rsidey = b->y - fy*back + ry*side;

        plot_set_brightness(px_min(255, b->t));
        plot_line(s, tipx, tipy, lsidex, lsidey);
        plot_line(s, tipx, tipy, rsidex, rsidey);
        plot_line(s, lsidex, lsidey, rsidex, rsidey);
    }

    plot_set_brightness(255);
}

void bullet_shoot(bullet_Bullet bullet) {
    for (int i = 0; i < bullets_MAX; i++) {
        bullet_Bullet *b = bullet_state.pool + i;
        if (b->t >= 1) continue;

        *b = bullet;
        break;
    }
}

bullet_Bullet *bullet_at(float x, float y, float r) {
    for (int i = 0; i < bullets_MAX; i++) {
        bullet_Bullet *b = bullet_state.pool + i;
        if (b->t < 1) continue;

        float dx = px_screenwrapped_delta(b->x, x);
        float dy = px_screenwrapped_delta(b->y, y);
        if (SDL_sqrtf(dx*dx + dy*dy) < r)
            return b;
    }
    return NULL;
}

void bullet_collide(bullet_Bullet *b) {
    b->t = 0;
}
