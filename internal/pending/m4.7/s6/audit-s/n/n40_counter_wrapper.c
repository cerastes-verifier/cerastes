#include <cerastes.h>
#include <stddef.h>

struct obj
{
    long v;
};

int *slot(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct obj *obj_get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int *pick(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    return slot();
}

int count(void)
{
    static int n = 0;
    if (n < 100)
    {
        ++n;
    }
    return n;
}

int use(void)
{
    struct obj *o = obj_get();
    o->v = 1;
    int k = count();
    CERASTES_CHECK(o->v == 1);
    return k < 0;
}
