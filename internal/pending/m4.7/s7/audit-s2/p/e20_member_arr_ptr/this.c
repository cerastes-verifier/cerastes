#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
struct T { int n; int a[2]; };
int use(void)
    CERASTES_ENSURES(1 == 1)
{
    static struct T s;
    struct T *t = &s;
    keep(t->a);
    int *g = get();
    s.a[0] = 3;
    *g = 5;
    CERASTES_CHECK(s.a[0] == 3);
    return 0;
}
