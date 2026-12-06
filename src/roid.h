#include <SDL3/SDL.h>

typedef struct {
    bool alive;
    float x, y, r, fx, fy, f; /* fx*fx + fy*fy = 1 */
} roid_Roid;

void roid_init(void);
void roid_update(void);
void roid_draw(SDL_Surface *surface);

typedef struct { int i; roid_Roid *roid; } roid_Iter;
bool roid_iter(roid_Iter *iter);

void roid_shot(roid_Roid *r);
roid_Roid *roid_at(float x, float y, float r);
