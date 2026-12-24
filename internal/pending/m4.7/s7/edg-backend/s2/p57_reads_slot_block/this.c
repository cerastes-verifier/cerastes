#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void get(int **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_owns_block(*pp))
    CERASTES_ENSURES(cerastes_reads(*pp) && cerastes_owns_block(*pp));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
{
    int *q = where();
}
