#include <cerastes.h>
#include <stddef.h>
static int gx;
static int bump(void)
    CERASTES_ENSURES(r, r == 5 && gx == 5)
{
    gx = 5;
    return 5;
}
static void h(int n, int a[++n]) { CERASTES_CHECK(n == 1); if (n != 1) { gx = 7; } }
int main(void)
{
    gx = 3;
    int a[9]; a[0] = 0; h(1, a);
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
