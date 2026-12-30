#include <cerastes.h>
void g(int *p, int *r)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*r))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*r));
void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int k = 0;
  g(p, &k);
  k = 1;
}
