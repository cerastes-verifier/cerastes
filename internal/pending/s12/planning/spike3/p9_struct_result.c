#include <cerastes.h>
#include <stdlib.h>
struct pt { int x; int y; };
struct pt probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && r.x == r.y)
{
  struct pt v = {0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && v.x == v.y)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return v;
    }
    i++;
  }
  return v;
}
