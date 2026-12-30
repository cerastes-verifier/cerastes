#include <cerastes.h>
int gv;
void g(int *a, int n, int *p)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n) && cerastes_owns(*p))
    CERASTES_ENSURES(n >= 0 && cerastes_owns_range(a, n) && cerastes_owns(*p));
void f(void)
    CERASTES_REQUIRES(cerastes_owns(gv))
    CERASTES_ENSURES(cerastes_owns(gv))
{
  int a[2] = {0, 0};
  g(a, 2, &gv);
  a[0] = 1;
}
