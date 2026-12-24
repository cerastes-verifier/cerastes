#include <cerastes.h>
#include <stddef.h>
static void bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1)
{
    ++*p;
}
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static int s;
    int *g = get();
    s = 3;
    bump(&s);
    *g = 5;
    CERASTES_CHECK(s == 4);
}
