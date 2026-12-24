#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
static int *pick(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int q;
    int *g = get();
    q = 3;
    *g = 5;
    CERASTES_CHECK(q == 3);
    return &q;
}
static int *f(int *p = pick())
    CERASTES_ENSURES(r, r == p)
{
    return p;
}
int use(void)
    CERASTES_ENSURES(1 == 1)
{
    static int s;
    keep(f());
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    return 0;
}
