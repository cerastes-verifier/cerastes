#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int loop(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(r, r == 0 && r == 1)
    CERASTES_DECREASES(n)
{
  return n == 0 ? loop(0) : loop(n - 1);
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_CHECK(loop(0) == 0 && loop(0) == 1);
  return 5;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
