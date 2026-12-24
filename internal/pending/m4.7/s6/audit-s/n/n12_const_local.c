#include <cerastes.h>
#include <stddef.h>
struct A { int v; int w; };
struct B { long k; };
const struct B *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));
const struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r))
{
    static const struct A s = {1, 2};
    return &s;
}
int use(void)
{
    const struct B *p = get();
    const struct A *q = where();
    return q->v + (p->k > 0);
}
