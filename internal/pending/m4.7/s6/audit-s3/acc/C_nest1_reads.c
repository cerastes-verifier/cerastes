#include <cerastes.h>
#include <stddef.h>
struct in { int a; int b; }; struct mid { struct in i; int c; struct in j; }; struct big { int z; struct mid m; struct { int y; } t; };
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));
struct big *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct big s;
    return &s;
}
void use(void)
{
    int *r = get();
    struct big *q = where();
    CERASTES_CHECK(&(*r) != &(q->m.i.a));
}
