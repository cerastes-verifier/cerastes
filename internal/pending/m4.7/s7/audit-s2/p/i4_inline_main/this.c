#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
inline int *get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
    return (int *)calloc(1, sizeof(int));
}
int main(void)
{
    static int s;
    keep(&s);
    int *g = get();
    if (g == NULL)
    {
        return 0;
    }
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    int v = s;
    if (v == 3)
    {
        free(g);
        return 0;
    }
    exit(1);
}
