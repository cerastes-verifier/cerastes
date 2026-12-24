#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct box
{
    CERASTES_OWNING int *p;
};

struct box get(void)
    CERASTES_ENSURES(r, 1 == 1);
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

struct box use(void)
{
    int *q = where();
    struct box w = get();
    if (w.p != NULL)
    {
        *q = 3;
        *w.p = 5;
        CERASTES_CHECK(*q == 3);
    }
    return w;
}
