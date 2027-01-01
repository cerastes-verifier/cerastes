#include <cerastes.h>
static int g = 0;
int bump(void)
CERASTES_REQUIRES(cerastes_owns(g) && g < 100 && g >= 0)
CERASTES_ENSURES(r, cerastes_owns(g) && g == cerastes_old(g) + 1 && r == g)
{
    g = g + 1;
    return g;
}
int two(int a, int b)
CERASTES_REQUIRES(0 <= a && a < 100 && 0 <= b && b < 100)
CERASTES_ENSURES(r, r == a * 10 + b)
{
    return a * 10 + b;
}
int main(void)
{
    int v = two(bump(), bump());
    CERASTES_CHECK(v == 12);
    return 0;
}
