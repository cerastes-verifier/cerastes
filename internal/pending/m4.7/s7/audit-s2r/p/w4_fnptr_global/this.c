#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_ENSURES(true);
typedef int *G(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
G *pick(void) CERASTES_ENSURES(r, r != NULL);

int run(void)
    CERASTES_ENSURES(true)
{
    static int s;
    s = 3;
    keep(&s);
    s = 3;
    G *f = pick(); int *g = f(); *g = 5;
    CERASTES_CHECK(s == 3);
    return s;
}
