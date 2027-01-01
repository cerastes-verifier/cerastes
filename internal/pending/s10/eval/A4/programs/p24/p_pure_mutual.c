#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int pb(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(r, r == 0 && r == 1)
    CERASTES_DECREASES(n);
CERASTES_PURE int pa(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(r, r == 0 && r == 1)
    CERASTES_DECREASES(n)
{
  return pb(n);
}
CERASTES_PURE int pb(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(r, r == 0 && r == 1)
    CERASTES_DECREASES(n)
{
  return pa(n);
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_CHECK(pa(0) == 0 && pa(0) == 1);
  return 5;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
