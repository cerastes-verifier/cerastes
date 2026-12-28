#include <cerastes.h>
int f(int c, int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[0] == 5 && p[1] == 7)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == 7)
{
  int *q = (int *)((c ? (void *)(int)(float)0 : p) + 1);
  return 7;
}
