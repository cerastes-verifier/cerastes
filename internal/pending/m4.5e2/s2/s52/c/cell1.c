#include <cerastes.h>

int get(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && r == *q)
{
  return *q;
}

int caller(void)
    CERASTES_ENSURES(r, 1 == 1)
{
  int a[4] = {1, 2, 3, 4};
  int x = get(&a[2]);
  return x;
}
