// auditor-L2 probe p18: the scope exit at a `break` out of the loop (a pointer into the array kept past it), a `return` inside the loop beside it. The read after the loop is of a dead array: must NOT verify.
#include <cerastes.h>
struct pt { int x; int y; };
int probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, 0 <= r && r <= 2)
{
  int i = 0;
  struct pt *p = 0;
  int got = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && got == 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i >= 0) {
      struct pt a[2];
      a[0].x = 2;
      if (i == 1) {
        p = &a[0];
        got = 1;
        break;
      }
    }
    if (i == 2) {
      return 0;
    }
    i++;
  }
  if (got == 1) {
    return p->x;
  }
  return 0;
}
