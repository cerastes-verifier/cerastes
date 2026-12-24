#include <cerastes.h>
#include <stddef.h>

struct st
{
    unsigned char c;
    int k;
};

int *get_int(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct st *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct st s;
    return &s;
}

int use(void)
{
    int *a = get_int();
    struct st *q = where();
    q->c = 1;
    *a = 0;
    CERASTES_CHECK(q->c == 1);
    return q->c;
}
