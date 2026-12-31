#include <cerastes.h>
void g(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));
void f(int *p, int *a, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && n >= 0 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns(*p) && n >= 0 && cerastes_owns_range(a, n))
{
  g(p);
}
