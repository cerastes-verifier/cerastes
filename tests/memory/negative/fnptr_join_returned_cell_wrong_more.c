// expect: error permission @ L40
// expect: error permission @ L41
// expect: error check @ L59
// expect: error check @ L60
// mode: c23, c++20
// twin: tests/memory/fnptr_join_returned_cell.c
// Pins: Audit M S1 (p4_bad.c; expectations from the auditor's c23 observations on the merge commit b0b4fb58, c++20 not observed): false claims about the returned cell and the `static` local (the second half of the file's functions: at most three `static` locals a unit)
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


int fd(slot_fn *g, int n)
    CERASTES_REQUIRES(g != NULL && 2 <= n && n <= 100)
{
  static int mine = 0;
  int *r = g();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(i == 0 || *r == 9)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    i++;
  }
  put(r);  // <- here
  return *r + mine * 0;  // <- here
}


int fe(slot_fn *g, int n)
    CERASTES_REQUIRES(g != NULL && 2 <= n && n <= 100)
{
  static int mine = 0;
  mine = 1;
  int *r = g();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int *t = g();
    *t = 4;
    i++;
  }
  CERASTES_CHECK(mine == 1);  // <- here
  CERASTES_CHECK(mine == 2);  // <- here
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
