#include <cerastes.h>

int *via_deref(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  return &*p;
}

int local_deref(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == *p)
{
  int *e = &*p;
  return *e;
}
