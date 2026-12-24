#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct box
{
    CERASTES_OWNING int *p;
};

struct box *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

struct box *use(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
    int *q = where();
    struct box *b = get();
    if (b->p != NULL)
    {
        *q = 3;
        *b->p = 5;
        CERASTES_CHECK(*q == 3);
    }
    return b;
}
