#include <cerastes.h>

/* If `continue` in the do-once were bound to the outer loop, k would stay 0 and i too. In C the continue
   leaves the do-once only, so k == i after the loop; this twin claims k == 0 and must fail. */
int f(int n)
CERASTES_REQUIRES(0 <= n && n <= 10)
CERASTES_ENSURES(r, r == 0)
{
  int i = 0;
  int k = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && k == 0)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
    do {
      if (i >= 0) {
        continue;
      }
      k = 100;
    } while (0);
    k = k + 1;
  }
  return k;
}

int main(void)
{
  int r = f(3);
  CERASTES_CHECK(r == 0);
  return 0;
}
