#include "common.h"
#include "roid.h"
#include "plot.h"

#define roid_MAX (1 << 8)

static struct {
    roid_Roid pool[roid_MAX];
} roid_state = {0};

void roid_init(void) {
    memset(&roid_state, 0, sizeof(roid_state));

    SDL_srand(2);
    for (int i = 0; i < 5; i++) {
        float a = SDL_randf() * SDL_PI_F * 2;
        roid_state.pool[i] = (roid_Roid) {
            .alive = true,
            .r = 27 + SDL_randf()*7,
            .x = SDL_randf() * ps_INNER_WINDOW_SIZE,
            .y = SDL_randf() * ps_INNER_WINDOW_SIZE,
            .fx = SDL_cosf(a), .fy = SDL_sinf(a), .f = SDL_randf()*0.01
        };
    }
}

void roid_update(void) {
    for (roid_Iter i = {0}; roid_iter(&i);) {

        /* quadratic wee */
        for (roid_Iter j = {0}; roid_iter(&j);) {
            if (i.roid == j.roid) continue;
            float dx = px_screenwrapped_delta(i.roid->x, j.roid->x);
            float dy = px_screenwrapped_delta(i.roid->y, j.roid->y);
            float r = i.roid->r + j.roid->r;
            float d = SDL_sqrtf(dx*dx + dy*dy);
            if (d < r) {
                if (d <= 0) d = 1;
                dx /= d, dy /= d;
                j.roid->fx = -dx, j.roid->fy = -dy;
                i.roid->fx =  dx, i.roid->fy =  dy;
            }
        }

        i.roid->x += i.roid->fx * i.roid->f;
        i.roid->y += i.roid->fy * i.roid->f;
        i.roid->x = px_wrapscreenf(i.roid->x);
        i.roid->y = px_wrapscreenf(i.roid->y);
    }
}

void roid_draw(SDL_Surface *surface) {
    for (roid_Iter i = {0}; roid_iter(&i);) {
        float last_x = i.roid->x + i.roid->r, last_y = i.roid->y + 0;
        for (int a = 1; a <= 8; a++) {
            float x = i.roid->x + i.roid->r*SDL_cosf((float)a / 8.0f * SDL_PI_F*2);
            float y = i.roid->y + i.roid->r*SDL_sinf((float)a / 8.0f * SDL_PI_F*2);
            plot_line(surface, last_x, last_y, x, y);
            last_x = x;
            last_y = y;
        }
    }
}

roid_Roid *roid_at(float x, float y, float r) {
    for (roid_Iter i = {0}; roid_iter(&i);) {
        float dx = px_screenwrapped_delta(i.roid->x, x);
        float dy = px_screenwrapped_delta(i.roid->y, y);
        if (SDL_sqrtf(dx*dx + dy*dy) < (r + i.roid->r))
            return i.roid;
    }
    return NULL;
}

bool roid_iter(roid_Iter *iter) {
    while (true) {
        iter->roid = roid_state.pool + iter->i;
        iter->i++;
        if (iter->i >= roid_MAX) return false;
        if (iter->roid->alive) return true;
    }
}

roid_Roid *roid_find_free(void) {
    for (int i = 0; i < roid_MAX; i++) {
        roid_Roid *roid = roid_state.pool + i;
        if (!roid->alive) return roid;
    }
    return NULL;
}

void roid_shot(roid_Roid *shot) {
    if (shot->r < 15.0f) {
        shot->alive = false;
        return;
    }

    for (int i = 0; i < 3; i++) {
        roid_Roid *r = roid_find_free();
        if (!r) continue;

        float a = SDL_randf() * SDL_PI_F * 2;
        float radius = shot->r / 3.0f;
        float fx = SDL_cosf(a);
        float fy = SDL_sinf(a);
        *r = (roid_Roid) {
            .alive = true,
            .r = radius,
            .x = shot->x + fx*radius*2,
            .y = shot->y + fy*radius*2,
            .fx = fx,
            .fy = fy,
            .f = px_max(0.4f, shot->f * 2.0f),
        };
    }

    shot->alive = false;
}
