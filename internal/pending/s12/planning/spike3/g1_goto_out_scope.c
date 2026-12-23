#include <cerastes.h>
#include <stdlib.h>
int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q))
{
  int r = 0;
  {
    int x = 0;
    int *px = &x;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n)
    CERASTES_DECREASES(n - i)
    while (i < n) {
      if (i == 3) {
        goto out;
      }
      i++;
    }
    r = *px;
  }
out:
  return r;
}
