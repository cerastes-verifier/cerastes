#include <cerastes.h>
int down(int *p)
CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p <= 10)
CERASTES_ENSURES(r, cerastes_owns(*p) && r == 3 && r == 4)
CERASTES_DECREASES(*p)
{
    *p = *p + 0;
    return down(p);
}
int main(void)
{
    int v = 0;
    CERASTES_CHECK(v == 0);
    return 0;
}
