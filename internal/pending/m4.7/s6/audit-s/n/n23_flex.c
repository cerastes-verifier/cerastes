#include <cerastes.h>
#include <stddef.h>
struct F { int n; int a[]; };
struct F *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct F *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct F s;
    return &s;
}
int use(void)
{
    struct F *p = get();
    struct F *q = where();
    q->n = 1;
    p->n = 2;
    return 0;
}
