#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
static void f(int **o, int *q)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o) && *o == q)
{
    *o = q;
}
int use(void)
    CERASTES_ENSURES(1 == 1)
{
    static int s;
    int *p = NULL;
    f(&p, &s);
    keep(p);
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    return 0;
}
