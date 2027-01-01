#include <cerastes.h>

int f(int n)
CERASTES_REQUIRES(0 <= n && n <= 10)
CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  int k = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && k == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    do {
      if (i >= 0) {
        continue;
      }
      k = 100;
    } while (0);
    k = k + 1;
    i = i + 1;
  }
  return k;
}

int main(void)
{
  int r = f(3);
  CERASTES_CHECK(r == 3);
  return 0;
}
