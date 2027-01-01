#include <cerastes.h>
static int g = 0;
int bump(void)
CERASTES_REQUIRES(cerastes_owns(g) && g < 100 && g >= 0)
CERASTES_ENSURES(r, cerastes_owns(g) && g == cerastes_old(g) + 1 && r == g)
{
    g = g + 1;
    return g;
}
struct P
{
    int a;
    int b;
};
int main(void)
{
    int t[2] = {bump(), bump()};
    struct P s = {bump(), bump()};
    CERASTES_CHECK(t[0] == 1 && t[1] == 2);
    CERASTES_CHECK(s.a == 3 && s.b == 4);
    return 0;
}
