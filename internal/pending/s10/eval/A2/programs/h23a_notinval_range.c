#include <cerastes.h>
void scan(CERASTES_NOT_INVALIDATING int *p, int n)
CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2)
CERASTES_ENSURES(cerastes_owns_range(p, n))
{
    p[0] = 1;
}
int main(void)
{
    int a[2] = {0, 0};
    scan(a, 2);
    CERASTES_CHECK(a[1] == 0);
    CERASTES_CHECK(a[0] == 0);
    return 0;
}
