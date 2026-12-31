#include <cerastes.h>
void g(int *rp, int *k, int *r, int *i)
    CERASTES_REQUIRES(cerastes_owns(*rp) && cerastes_owns(*k) && cerastes_owns(*r) && cerastes_owns(*i))
    CERASTES_ENSURES(cerastes_owns(*rp) && cerastes_owns(*k) && cerastes_owns(*r) && cerastes_owns(*i));
void f(int *rp)
    CERASTES_REQUIRES(cerastes_owns(*rp))
    CERASTES_ENSURES(cerastes_owns(*rp))
{
  int k = 0;
  int r = 0;
  int i = 0;
  g(rp, &k, &r, &i);
}
