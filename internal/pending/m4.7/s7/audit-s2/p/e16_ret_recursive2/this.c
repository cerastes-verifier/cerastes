#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
static int *id(int *q, int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(r, r == q)
    CERASTES_DECREASES(n)
{
    if (n > 0) { return id(q, n - 1); }
    return q;
}
int use(void)
    CERASTES_ENSURES(1 == 1)
{
    static int s;
    keep(id(&s, 2));
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    return 0;
}
