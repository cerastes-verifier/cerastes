// auditor-L2 probe p10b_return_after
#include <cerastes.h>
struct pt { int x; int y; };
int probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, 0 <= r && r <= 2)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i < 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int v = 0;
    if (i >= 0) {
      struct pt a[2];
      a[0].x = 2;
      v = a[0].x;
    }
    if (i == 2) {
      return v;
    }
    i++;
  }
  if (n == 1) {
    return 1;
  }
}
