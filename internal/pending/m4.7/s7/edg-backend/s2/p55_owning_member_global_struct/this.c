#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct box
{
    CERASTES_OWNING int *p;
};

struct box g;
void refill(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
    int *q = where();
    refill();
    if (g.p != NULL)
    {
        *q = 3;
        *g.p = 5;
        CERASTES_CHECK(*q == 3);
    }
}
