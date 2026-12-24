#include <cerastes.h>
#include <stddef.h>
int x;
inline void tick(void)
    CERASTES_ENSURES(1 == 1)
{
}
int **where(void)
    CERASTES_REQUIRES(cerastes_owns(x))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(x))
{
    CERASTES_OWNING static int *t = NULL;
    tick();
    if (t != NULL)
    {
        x = 5;
        *t = 3;
        CERASTES_CHECK(x == 5);
    }
    return &t;
}
