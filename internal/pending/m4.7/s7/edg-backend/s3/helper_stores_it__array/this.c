#include <cerastes.h>
#include <stddef.h>
int *gp;
static void set(int **d, int *p)
    CERASTES_REQUIRES(cerastes_owns(*d) && cerastes_live(p))
    CERASTES_ENSURES(cerastes_owns(*d) && *d == p && cerastes_live(p))
{
    *d = p;
}
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp))
{
    static int s[2];
    int *g = get();
    s[0] = 3;
    *g = 5;
    CERASTES_CHECK(s[0] == 3);
    set(&gp, s);
}
