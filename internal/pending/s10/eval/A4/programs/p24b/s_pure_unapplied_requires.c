#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int inv(int x)
    CERASTES_REQUIRES(x != 0)
{
  return 10 / x;
}

int idx(int v)
    CERASTES_REQUIRES(v == 0 || inv(v) > 100)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  return v == 0 ? 0 : 5;
}

int caller(int v)
    CERASTES_REQUIRES(inv(v) > 100)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  return 5;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx(0)];
}
