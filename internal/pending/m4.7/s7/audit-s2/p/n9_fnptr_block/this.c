#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
typedef int *gf(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
void u(gf *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(1 == 1)
{
    int *p = f();
    if (p != NULL) { free(p); }
}
