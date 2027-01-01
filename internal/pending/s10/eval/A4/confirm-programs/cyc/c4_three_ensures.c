#include <cerastes.h>

CERASTES_PURE int f(int x);
CERASTES_PURE int g(int x);

CERASTES_PURE int k(int x)
    CERASTES_ENSURES(r, r == 0 && f(x) == 0);

CERASTES_PURE int g(int x)
{
  return k(x);
}

CERASTES_PURE int f(int x)
{
  return x * 0 + 1 + g(x);
}

CERASTES_PURE int k(int x)
    CERASTES_ENSURES(r, r == 0 && f(x) == 0)
{
  return x * 0;
}

int idx(int v)
    CERASTES_REQUIRES(v == 5)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_CHECK(k(0) == 0);
  CERASTES_CHECK(f(0) == 0);
  return v;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx(5)];
}
