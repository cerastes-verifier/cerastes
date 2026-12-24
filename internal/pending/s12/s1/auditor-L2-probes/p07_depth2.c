// auditor-L2 probe p07_depth2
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
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j < 2 && 0 <= i && i < 3)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      int v = 0;
      if (j >= 0) {
        struct pt a[2];
        a[0].x = 2;
        v = a[0].x;
      }
      if (j == 1) {
        return v;
      }
      j++;
    }
  }
}
