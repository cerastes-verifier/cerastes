#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
CERASTES_OWNING int *get(void)
    CERASTES_ENSURES(r, r != NULL);
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
void u(void)
    CERASTES_ENSURES(1 == 1)
{
    int *p = get();
    free(p);
}
