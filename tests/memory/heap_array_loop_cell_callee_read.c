// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19, "Amended by S11" (19a): a loop invariant reads `*r`, a pointer a declared function hands back (`ensures(r, cerastes_owns(*r) && *r == 1)`), so `f` holds no block token for it, in a loop that neither reads nor writes it, beside an unrelated `int` array
// Pre-registered from lint-owner report 3 (item 1) and its probe arm-twin2/twin2.c, before any run of this file
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int *cell(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 1);

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *r = cell();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*r == 1)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return r == NULL ? -1 : 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
