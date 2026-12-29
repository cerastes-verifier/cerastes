#include <cerastes.h>
#include <limits.h>
#define DEFINE_MAX(T, name, init) static T max_##name(T a, T b) { return a > b ? a : b; } enum { limit_##name = init };
DEFINE_MAX(int, int, INT_MAX)
DEFINE_MAX(short, short, SHRT_MAX)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
