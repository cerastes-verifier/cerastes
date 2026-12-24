#include <cerastes.h>
#include <stddef.h>
struct in { int k; }; struct mid { struct in i; }; struct one { struct mid m; };
struct one *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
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
    q->m.i.k = 3;
    r->m.i.k = 5;
    CERASTES_CHECK(q->m.i.k == 3);
}
