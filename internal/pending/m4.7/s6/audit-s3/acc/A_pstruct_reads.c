#include <cerastes.h>
#include <stddef.h>
struct n { int k; }; struct n g1; struct n g2;
struct n * *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));
struct n * *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct n * s;
    return &s;
}
void use(void)
{
    struct n * *r = get();
    struct n * *q = where();
    CERASTES_CHECK(&(*r) != &(*q));
}
