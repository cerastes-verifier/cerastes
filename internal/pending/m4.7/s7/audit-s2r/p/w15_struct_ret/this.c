#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_ENSURES(true);
struct R { int *p; };
struct R get(void) CERASTES_ENSURES(r, r.p != NULL && cerastes_owns(*r.p));

int run(void)
    CERASTES_ENSURES(true)
{
    static int s;
    s = 3;
    keep(&s);
    s = 3;
    struct R g = get(); *g.p = 5;
    CERASTES_CHECK(s == 3);
    return s;
}
