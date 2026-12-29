#include <cerastes.h>
#include <limits.h>
#define DEFINE_OPT(n, T, ...) static int opt_##n(void) { T v[] = { __VA_ARGS__ }; return (int)v[0]; }
DEFINE_OPT(a, int, INT_MAX, 1, 2)
DEFINE_OPT(b, short, SHRT_MAX)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
