#include <cerastes.h>
#include <stdint.h>
struct cfg { int width; int height; };
#define GETTER(T, f) static int T##_get_##f(struct T s) CERASTES_ENSURES(r, r == s.f) { return s.f; }
GETTER(cfg, width)
GETTER(cfg, height)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    struct cfg c = {1, 2};
    return cfg_get_width(c);
}
