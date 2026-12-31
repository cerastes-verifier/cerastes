#include <cerastes.h>
#include <stddef.h>
int f(const int *p, const int *q)
    CERASTES_REQUIRES(p != NULL)
{
  int x = 0;
  const int *l = &x;
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 3)
  CERASTES_INVARIANT(p != NULL && l != NULL)
  CERASTES_DECREASES(3 - k)
  while (k < 3) {
    CERASTES_CHECK(p != NULL);
    CERASTES_CHECK(l != NULL);
    CERASTES_CHECK(q == NULL || q != NULL);
    k = k + 1;
  }
  return k;
}
