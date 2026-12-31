#include <cerastes.h>
void g(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));
void f(int *p, int *q, int *r)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_owns(*r))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_owns(*r))
{
  g(p);
}
