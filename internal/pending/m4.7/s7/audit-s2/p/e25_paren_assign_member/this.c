#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
struct T { int n; int m; };
int use(void)
    CERASTES_ENSURES(1 == 1)
{
    static struct T s;
    struct T *t;
    keep(&(t = &s)->n);
    int *g = get();
    s.n = 3;
    *g = 5;
    CERASTES_CHECK(s.n == 3);
    return 0;
}
