#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
int use(void)
    CERASTES_ENSURES(1 == 1)
{
    static int s[3];
    keep(s + (0, 1));
    int *g = get();
    s[1] = 3;
    *g = 5;
    CERASTES_CHECK(s[1] == 3);
    return 0;
}
