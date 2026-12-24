#include <cerastes.h>
#include <stddef.h>
void grab(int *p, int c)
    CERASTES_REQUIRES(p != NULL && (c == 0 || cerastes_owns(*p)))
    CERASTES_ENSURES(cerastes_owns(*p));
int f(int *q)
    CERASTES_REQUIRES(q != NULL && cerastes_live(q))
    CERASTES_ENSURES(cerastes_live(q))
{
    static int s;
    s = 3;
    grab(q, 0);
    *q = 5;
    CERASTES_CHECK(s == 3);
    return s;
}
