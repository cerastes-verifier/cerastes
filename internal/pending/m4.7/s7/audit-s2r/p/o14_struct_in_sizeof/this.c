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
    int k = (int)sizeof(struct { int a; int b[2]; }); (void)k;
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
