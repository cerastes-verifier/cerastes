#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *pick(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    return &s;
}
int use(void)
    CERASTES_ENSURES(1 == 1)
{
    return pick() != NULL ? 1 : 0;
}
struct K { int *m(void) { return pick(); } static int *t(void); };
int *K::t(void) { return pick(); }
