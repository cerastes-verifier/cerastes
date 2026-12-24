#include <cerastes.h>
#include <stddef.h>
int *make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
