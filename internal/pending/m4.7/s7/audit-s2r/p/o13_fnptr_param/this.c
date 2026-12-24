#include <cerastes.h>
#include <stddef.h>
static int gx;
static int bump(void)
    CERASTES_ENSURES(r, r == 5 && gx == 5)
{
    gx = 5;
    return 5;
}
static void h3(int (*f)(int a[bump()])) CERASTES_ENSURES(gx == cerastes_old(gx)) { }
int main(void)
{
    gx = 3;
    h3(0);
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
