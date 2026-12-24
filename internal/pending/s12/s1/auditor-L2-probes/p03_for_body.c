// auditor-L2 probe p03_for_body
#include <cerastes.h>
struct pt { int x; int y; };
int probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, 0 <= r && r <= 2)
{
  int i = 0;
  int v = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && 0 <= v && v <= 2)
  CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3; i++) {
    if (i == 2) {
      return v;
    }
    struct pt a[2];
    a[0].x = 2;
    v = a[0].x;
  }
}
