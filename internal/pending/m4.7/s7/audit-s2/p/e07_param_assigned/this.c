#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
static void f(int *q, int *o)
    CERASTES_REQUIRES(cerastes_live(o))
    CERASTES_ENSURES(cerastes_live(o))
{
    q = o;
    keep(q);
}
int use(void)
    CERASTES_ENSURES(1 == 1)
{
    static int s;
    f(NULL, &s);
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    return 0;
}
