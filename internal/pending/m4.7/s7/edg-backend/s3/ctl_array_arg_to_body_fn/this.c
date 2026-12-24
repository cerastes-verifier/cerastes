#include <cerastes.h>
#include <stddef.h>
static void fill(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && p[0] == 7)
{
    p[0] = 7;
}
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static int s[2];
    int *g = get();
    s[0] = 3;
    fill(s);
    *g = 5;
    CERASTES_CHECK(s[0] == 7);
}
