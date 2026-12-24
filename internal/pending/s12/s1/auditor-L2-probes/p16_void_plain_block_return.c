// auditor-L2 probe p16: p12 in a `void` function (no `assert false` at the end): what the lint before the fix says of the shape
#include <cerastes.h>
struct pt { int x; int y; };
void probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 2) {
      int v = 0;
      {
        struct pt a[2];
        a[0].x = 2;
        v = a[0].x;
      }
      (void)v;
      return;
    }
    i++;
  }
}
