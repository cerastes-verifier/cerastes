#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int g(int x);
CERASTES_PURE int f(int x)
    CERASTES_ENSURES(r, r == g(x) + 1)
{
  (void)x;
  return 0;
}
CERASTES_PURE int g(int x)
    CERASTES_ENSURES(r, r == f(x) + 1)
{
  (void)x;
  return 0;
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_CHECK(f(0) == g(0) + 1 && g(0) == f(0) + 1);
  return 5;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
