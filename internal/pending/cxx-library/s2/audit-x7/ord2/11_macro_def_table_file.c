#include <cerastes.h>
#include <limits.h>
#define OPT(name, def, lo, hi)     static int opt_##name(int v) CERASTES_ENSURES(r, r >= lo && r <= hi)     { return v < lo ? lo : v > hi ? hi : v; }
OPT(threads, 4, 1, SHRT_MAX)
OPT(depth, 4, 0, INT_MAX)
OPT(bias, 4, INT_MIN, INT_MAX)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return opt_threads(1) >= 1;
}
