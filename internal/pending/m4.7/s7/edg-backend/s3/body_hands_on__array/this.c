#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
static void pass(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p))
{
    keep(p);
}
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static int s[2];
    int *g = get();
    s[0] = 3;
    *g = 5;
    CERASTES_CHECK(s[0] == 3);
    pass(s);
}
