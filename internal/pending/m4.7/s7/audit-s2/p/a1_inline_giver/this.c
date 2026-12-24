#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
inline int *get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
    int *p = (int *)calloc(1, sizeof(int));
    return p;
}
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    int *g = get();
    if (g != NULL)
    {
        s = 3;
        *g = 5;
        CERASTES_CHECK(s == 3);
        free(g);
    }
    return &s;
}
