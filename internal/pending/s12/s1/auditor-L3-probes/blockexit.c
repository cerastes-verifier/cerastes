// auditor-L probe S1: an array of structures in an `if` block of a loop, a pointer into it kept past the block, a `return` inside the loop after it, no `return` outside the loop.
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
    struct pt *p = 0;
    if (i >= 0) {
      struct pt a[2];
      a[0].x = 2;
      p = &a[0];
    }
    if (i == 2) {
      return p->x;
    }
    i++;
  }
}
