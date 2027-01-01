#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int down(int n)
    CERASTES_ENSURES(r, r == 0 && r == 1)
    CERASTES_DECREASES(n)
{
  return down(n - 1);
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_CHECK(down(0) == 0 && down(0) == 1);
  return 5;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
