#include <cerastes.h>
#include <stddef.h>

int *pick(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void f(int *p, int *y)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int *r = pick(y);
  *r = 1;
}
