#define ps_OS_WINDOW_SIZE    481
#define ps_INNER_WINDOW_SIZE 480

#define dbg() __builtin_debugtrap()
#define px_min(x, y) (((x) < (y)) ? (x) : (y))
#define px_max(x, y) (((x) > (y)) ? (x) : (y))
#define px_wrapf(x, y) (((x) < 0) ? ((y) - SDL_fmodf(SDL_fabsf(x), y)) : SDL_fmodf(x, y))
#define px_wrap(x, y) (((x) < 0) ? ((y) - (SDL_abs(x) % (y))) : ((x) % (y)))

// #define px_wrap(x, y) ( (abs(x) % y) - (((x) < 0)*(y)) )

#define px_wrapscreenf(x) px_wrapf(x, ps_INNER_WINDOW_SIZE)
#define px_wrapscreen(x) px_wrap(x, ps_INNER_WINDOW_SIZE+1)

float px_screenwrapped_delta(float x0, float y0);
