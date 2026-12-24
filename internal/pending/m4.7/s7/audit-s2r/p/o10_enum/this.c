#include <cerastes.h>
#include <stddef.h>
static int gx;
static int bump(void)
    CERASTES_ENSURES(r, r == 5 && gx == 5)
{
    gx = 5;
    return 5;
}

int main(void)
{
    gx = 3;
    enum { E = sizeof(bump()) }; int k = E; (void)k;
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
