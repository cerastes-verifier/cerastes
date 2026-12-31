#include <cerastes.h>
#include <stdlib.h>
CERASTES_PURE bool z(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 0; }
void f(int c)
{
  int a[3] = {0};
  CERASTES_INVARIANT(c > 0 || cerastes_forall(z, a, 3))
  do { a[0] = 0; } while (0);
}
