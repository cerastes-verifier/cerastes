#include <cerastes.h>
#include <stddef.h>
struct two { int a; int b; };
int (*get(void))[2] CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct two *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static struct two s; return &s; }
int use(void)
{
    int (*p)[2] = get();
    struct two *q = where();
    q->b = 3;
    (*p)[1] = 5;
    CERASTES_CHECK(q->b == 3);
    return q->b;
}
