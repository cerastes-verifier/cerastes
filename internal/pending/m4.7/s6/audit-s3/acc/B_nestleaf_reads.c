#include <cerastes.h>
#include <stddef.h>
struct in { int k; }; struct mid { struct in i; }; struct one { struct mid m; };
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(void)
{
    int *r = get();
    struct one *q = where();
    CERASTES_CHECK(&(*r) != &(q->m.i.k));
}
