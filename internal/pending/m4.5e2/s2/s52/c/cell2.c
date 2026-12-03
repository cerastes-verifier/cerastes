#include <cerastes.h>

int get(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && r == *q)
{
  return *q;
}

void set(int *q, int v)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q) && *q == v)
{
  *q = v;
}

int caller(void)
    CERASTES_ENSURES(r, 0 <= 1)
{
  int a[4] = {1, 2, 3, 4};
  set(&a[2], 9);
  int x = get(&a[2]);
  return x;
}
