// auditor-L2 probe p04_do_body
#include <cerastes.h>
struct pt { int x; int y; };
int probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, 0 <= r && r <= 2)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(3 - i)
  do {
    struct pt a[2];
    a[0].x = 2;
    if (i == 2) {
      return a[0].x;
    }
    i++;
  } while (i < 3);
}
