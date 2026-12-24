#include <cerastes.h>
#include <stddef.h>
int g1; int g2;
int * *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));
int * *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int * s;
    return &s;
}
void use(void)
{
    int * *r = get();
    int * *q = where();
    CERASTES_CHECK(&(*r) != &(*q));
}
