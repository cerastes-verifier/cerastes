#include <cerastes.h>
#include <stddef.h>

long *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));
long *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static long s;
    return &s;
}
void use(void)
{
    long *r = get();
    long *q = where();
    CERASTES_CHECK(&(*r) != &(*q));
}
