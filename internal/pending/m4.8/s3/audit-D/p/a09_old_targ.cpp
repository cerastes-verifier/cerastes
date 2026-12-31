#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == cerastes::old<int>(*p))
{
  return *p;
}
