// expect: error check @ L40
// expect: error check @ L43
// expect: error check @ L64
// mode: c23, c++20
// twin: tests/memory/fnptr_join_returned_cell.c
// Pins: Audit M S1 (p4_bad.c; expectations from the auditor's c23 observations on the merge commit b0b4fb58, c++20 not observed): false claims about the returned cell and the `static` local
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

void put(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p));


int fa(slot_fn *g, int n)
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
    CERASTES_CHECK(i < 0);  // <- here
    i++;
  }
  CERASTES_CHECK(*r == 8);  // <- here
  return mine * 0;
}


int fc(slot_fn *g, int n)
    CERASTES_REQUIRES(g != NULL && 2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  static int mine = 0;
  int *r = g();
  mine = 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(i == 0 || *r == 9)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    mine = i + 2;
    i++;
  }
  CERASTES_CHECK(mine == 1);  // <- here
  return mine * 0;
}


int arr(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
