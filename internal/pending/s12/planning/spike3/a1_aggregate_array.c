#include <cerastes.h>
#include <stdlib.h>
struct pt { int x; int y; };
int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 3)
    CERASTES_ENSURES(r, cerastes_owns_block(q))
{
  struct pt a[2];
  a[0].x = 0;
  a[0].y = 0;
  a[1].x = 0;
  a[1].y = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 2) {
      return 1;
    }
    i++;
  }
  return a[0].x;
}
