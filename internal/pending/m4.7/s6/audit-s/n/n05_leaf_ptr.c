#include <cerastes.h>
#include <stddef.h>
struct A { int *a; int *b; };
int **get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}
int use(void)
{
    int **p = get();
    struct A *q = where();
    q->a = NULL;
    *p = NULL;
    return 0;
}
