// auditor-L3 probe (not a test): a `return` and, behind a label after it, a second `return` of the address of the array's element, both in the array's block
#include <cerastes.h>
#include <stdlib.h>
struct pt { int x; int y; };
int *probe(int n, int k)
    CERASTES_REQUIRES(0 <= n && n <= 3 && 0 <= k && k <= 3)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    {
      struct pt a[2];
      a[0].x = 1;
      int *p = &a[0].x;
      if (k == 1) {
        goto out;
      }
      i = i + a[0].x;
      return NULL;
    out:
      return p;
    }
  }
  return NULL;
}
