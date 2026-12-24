#include <cerastes.h>
#include <stddef.h>
void tick(void)
    CERASTES_ENSURES(1 == 1);
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int **where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    CERASTES_OWNING static int *t = NULL;
    int *g = get();
    tick();
    if (t != NULL)
    {
        *g = 5;
        *t = 3;
        CERASTES_CHECK(*g == 5);
    }
    return &t;
}
