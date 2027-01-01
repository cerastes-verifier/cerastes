#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int one(int x)
    CERASTES_ENSURES(r, r == 2)
{
  return x * 0 + 1;
}

int idx(int v)
    CERASTES_REQUIRES(v == 1)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_CHECK(one(0) == 2);
  return v + 4;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx(1)];
}
