#include <cerastes.h>
struct W { int a[3]; int n; };
void touch(struct W *p, int i)
    CERASTES_REQUIRES(0 <= i && cerastes_owns(p[i]))
    CERASTES_ENSURES(cerastes_owns(p[i]))
{
}
void f(struct W *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
    touch(p, 1);
}
