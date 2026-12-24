#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE int *idp(int *p)
{
    return p;
}
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *where(void)
{
    static int s;
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    return idp(&s);
}
