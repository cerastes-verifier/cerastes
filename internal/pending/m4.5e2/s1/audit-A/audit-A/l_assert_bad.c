#include <cerastes.h>
#include <assert.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  int *q = p + 2;
  assert(q - p == 1);
  return 0;
}
