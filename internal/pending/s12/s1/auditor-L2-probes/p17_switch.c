// auditor-L2 probe p17: arrays of structures in the blocks of a `switch` inside a loop, a `break` inside one block and after the other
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
    switch (i) {
      case 0: {
        struct pt a[2];
        a[0].x = 1;
        v = a[0].x;
        break;
      }
      case 1: {
        struct pt b[2];
        b[0].x = 2;
        v = b[0].x;
      }
      break;
      default:
        break;
    }
    if (i == 2) {
      return v;
    }
    i++;
  }
}
