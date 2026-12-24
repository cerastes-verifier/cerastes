#include <cerastes.h>
#include <stddef.h>
static int *id(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, r == p && cerastes_live(p))
{
    return p;
}
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *where(void)
{
    static int s[2];
    int *g = get();
    s[0] = 3;
    *g = 5;
    CERASTES_CHECK(s[0] == 3);
    return id(s);
}
