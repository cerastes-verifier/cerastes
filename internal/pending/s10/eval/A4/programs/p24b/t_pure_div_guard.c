#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int inv(int x)
{
  return 10 / x;
}

int idx(int v)
    CERASTES_REQUIRES(v == 0)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_CHECK(inv(v) == inv(v));
  return v;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx(0)];
}
