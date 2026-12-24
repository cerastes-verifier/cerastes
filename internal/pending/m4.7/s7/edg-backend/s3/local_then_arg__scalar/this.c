#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static int s;
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    int *p = &s;
    keep(p);
}
