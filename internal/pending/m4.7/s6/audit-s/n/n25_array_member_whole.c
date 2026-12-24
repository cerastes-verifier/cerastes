#include <cerastes.h>
#include <stddef.h>
struct T { int a[4]; };
struct T *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct T *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct T s;
    return &s;
}
int use(void)
{
    struct T *p = get();
    struct T *q = where();
    q->a[1] = 3;
    p->a[0] = 5;
    CERASTES_CHECK(q->a[1] == 3);
    return 0;
}
