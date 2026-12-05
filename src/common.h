#define dbg() __builtin_debugtrap()
#define px_min(x, y) (((x) < (y)) ? (x) : (y))
#define px_max(x, y) (((x) > (y)) ? (x) : (y))
#define px_wrapf(x, y) (((x) < 0) ? ((y) - SDL_fmodf(SDL_fabsf(x), y)) : SDL_fmodf(x, y))
