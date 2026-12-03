#include <cerastes.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  int *a[2] = {NULL, NULL};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(a[1] == NULL || cerastes_owns_block(a[1]))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i += 1;
  }
  return a[0] == NULL ? 0 : 1;
}
