#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  int *e = p + 2;
  if (e - 1) {
    return 1;
  }
  return 0;
}
