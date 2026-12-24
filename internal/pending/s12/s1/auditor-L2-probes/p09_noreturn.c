// auditor-L2 probe p09_noreturn
#include <stdlib.h>
#include <cerastes.h>
struct pt { int x; int y; };
[[noreturn]] void probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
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
      abort();
    }
    if (v == 7) {
      return;
    }
    i++;
  }
}
