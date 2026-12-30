// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a later invariant clause is checked under the earlier ones, which read `*r` through the loop's pointer local, once where the function holds the block's token (`r = p`) and once where it holds the cell alone (`r = cell()`); the later clause reaches `INT_MAX` exactly at the largest `n`
// Pre-registered (M4.8 session 2), before this file's first run: verified in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int *cell(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 1);

int array_later_clause(int n)
    CERASTES_REQUIRES(50 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 1;
  int *r = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*r == 1)
  CERASTES_INVARIANT(n + 2147483547 > 0)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  free(r);
  return 0;
}

int cell_later_clause(int n)
    CERASTES_REQUIRES(50 <= n && n <= 100)
{
  int *r = cell();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*r == 1)
  CERASTES_DECREASES(n - i)
  CERASTES_INVARIANT(n + 2147483547 > 0)
  while (i < n) {
    i++;
  }
  return r == NULL ? -1 : 0;
}

int beside_an_array(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
