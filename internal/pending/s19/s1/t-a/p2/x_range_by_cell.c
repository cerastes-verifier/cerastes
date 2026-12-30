#include <cerastes.h>
void g(int *a, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(n >= 0 && cerastes_owns_range(a, n));
void f(int *p, int *a, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && n >= 0 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns(*p) && n >= 0 && cerastes_owns_range(a, n))
{
  g(a, n);
}
