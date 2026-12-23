#include <cerastes.h>
#include <stdlib.h>
int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return 3;
    }
    if (i == 5) {
      return 5;
    }
    i++;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n)
  CERASTES_DECREASES(n - j)
  while (j < n) {
    if (j == 2) {
      return 2;
    }
    j++;
  }
  return 0;
}
