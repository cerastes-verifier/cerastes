#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct wrap
{
    int *p;
};
struct wrap *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r) && cerastes_owns_block(r->p));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

struct wrap *use(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r) && cerastes_owns_block(r->p))
{
    int *q = where();
    struct wrap *w = get();
    *q = 3;
    *w->p = 5;
    CERASTES_CHECK(*q == 3);
    return w;
}
