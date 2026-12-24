#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct wrap
{
    int *p;
};

struct wrap *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && cerastes_owns_block(r->p));
struct wrap *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct wrap s;
    return &s;
}

void use(void)
{
    struct wrap *q = where();
    struct wrap *w = get();
    q->p = NULL;
    *w->p = 5;
    CERASTES_CHECK(q->p == NULL);
    free(w->p);
}
