#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
extern "C" __attribute__((gnu_inline)) inline int *get() CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
    int *p = (int *)calloc(1, sizeof(int));
    return p;
}
extern "C" int *where(int **addr, int *seen)
    CERASTES_REQUIRES(cerastes_owns(*addr) && cerastes_owns(*seen))
    CERASTES_ENSURES(r, cerastes_owns(*addr) && cerastes_owns(*seen) && *seen == 3 && (r == NULL || cerastes_owns_block(r)))
{
    static int s;
    int *g = get();
    s = 3;
    if (g != NULL)
    {
        *g = 5;
        CERASTES_CHECK(s == 3);
    }
    *seen = s;
    *addr = &s;
    return g;
}
