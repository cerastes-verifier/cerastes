#include <cerastes.h>
bool f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r)
{
  int *q = p + 1;
  bool b = p > q;
  return b;
}
