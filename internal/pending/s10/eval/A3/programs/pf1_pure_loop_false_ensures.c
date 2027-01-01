#include <cerastes.h>

CERASTES_PURE int tri(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == 0)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= 10 * i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    s = s + i;
    i = i + 1;
  }
  return s;
}

int main(void)
{
  CERASTES_CHECK(tri(3) == 0);
  return 0;
}
