// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19 "Amended by S11": a user invariant reads through `r = p`, `p` from `malloc`, so the function holds the block's token and the RANGE arm of the read chain is the one that is on; the clause is true of the cell and verifies
// Pre-registered from S11 session 1's audit LA-r probe range_bad.c, before any run of this file
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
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
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  free(r);
  return 0;
}
