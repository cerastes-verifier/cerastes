#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int up(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, x >= 99 || r == up(x + 1) + 1)
{
  (void)x;
  return 0;
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_CHECK(up(0) == up(1) + 1);
  return up(0) == up(1) + 1 ? 5 : 0;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
