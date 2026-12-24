#include <cerastes.h>
#include <stddef.h>
struct in { int k; }; struct mid { struct in i; }; struct one { struct mid m; };
struct one *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(void)
{
    struct one *r = get();
    struct one *q = where();
    CERASTES_CHECK(&(r->m.i.k) != &(q->m.i.k));
}
