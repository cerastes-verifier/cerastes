#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct w { int *p; int n; };
struct w get(void)
    CERASTES_ENSURES(r, r.p == NULL || cerastes_owns_block(r.p));
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
void u(void)
    CERASTES_ENSURES(1 == 1)
{
    struct w x = get();
    if (x.p != NULL) { free(x.p); }
}
