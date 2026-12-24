#include <cerastes.h>
#include <stddef.h>
int *gp;
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp))
{
    static int s;
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    gp = &s;
}
