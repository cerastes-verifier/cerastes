// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: Audit M S1 (p4_ok.c; expectations from the auditor's c23 observations on the merge commit b0b4fb58, c++20 not observed): the one-cell place of a cell that a call through a contract type returned, a `static` local held
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int *slot_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int *slot(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s = 0;
  return &s;
}

int f(slot_fn *g, int n)
    CERASTES_REQUIRES(g != NULL && 2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  static int mine = 0;
  int *r = g();
  mine = 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(i == 0 || *r == 9)
  CERASTES_INVARIANT(mine == 1)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
  CERASTES_CHECK(*r == 9);
  CERASTES_CHECK(mine == 1);
  return mine * 0;
}

int use(void)
{
  return f(slot, 3);
}

int arr(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
