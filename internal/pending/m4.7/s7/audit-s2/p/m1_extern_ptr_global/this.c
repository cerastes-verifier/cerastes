#include <cerastes.h>
#include <stddef.h>
extern int *gp;
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
void lend(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp) && gp != NULL && cerastes_owns(*gp));
int f(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp))
{
    static int s;
    keep(&s);
    lend();
    s = 3;
    *gp = 5;
    CERASTES_CHECK(s == 3);
    return s;
}
