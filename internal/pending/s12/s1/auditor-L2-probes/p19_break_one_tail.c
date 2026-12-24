// auditor-L2 probe p19: as p18 with one `return` after the loop: the scope exit at a `break` (a pointer into the array kept past it). The read after the loop is of a dead array: must NOT verify.
#include <cerastes.h>
struct pt { int x; int y; };
int probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, 0 <= r && r <= 2)
{
  int i = 0;
  struct pt *p = 0;
  CERASTES_INVARIANT(0 <= i && i < 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i >= 0) {
      struct pt a[2];
      a[0].x = 2;
      if (i == 1) {
        p = &a[0];
        break;
      }
    }
    if (i == 2) {
      return 0;
    }
    i++;
  }
  return p->x;
}
