#include <cerastes.h>
int *probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, r == nullptr || cerastes_owns(*r))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int x = 0;
    if (i == 1) {
      int *p = &x;
      return p;
    }
    i++;
  }
  return nullptr;
}
