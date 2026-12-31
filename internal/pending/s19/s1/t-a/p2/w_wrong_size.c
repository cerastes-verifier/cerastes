#include <cerastes.h>
void g(int *a, int n, int *p)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n) && cerastes_owns(*p))
    CERASTES_ENSURES(n >= 0 && cerastes_owns_range(a, n) && cerastes_owns(*p));
void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int a[2] = {0, 0};
  g(a, 3, p);
  a[0] = 1;
}
