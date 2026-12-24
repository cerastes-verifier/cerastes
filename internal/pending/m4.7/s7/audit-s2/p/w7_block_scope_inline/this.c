#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
    *p = 1;
}
static void z(void) CERASTES_ENSURES(1 == 1) { inline void bump(int *p); }
int use(void)
    CERASTES_ENSURES(1 == 1)
{
    static int s;
    bump(&s);
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    return s;
}
