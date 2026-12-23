// expect: error permission @ L33
// expect: error check @ L50
// mode: c23, c++20
// twin: tests/memory/fnptr_join_kept_cell.c
// Pins: Audit M S1 (p6_bad.c; expectations from the auditor's c23 observations on the merge commit b0b4fb58, c++20 not observed): one false claim per function (the second half: at most three `static` locals a unit)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int *get(void)
    CERASTES_ENSURES(r, cerastes_owns(*r));
void put(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p));


int f31(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
{
  static int mine = 0;
  int *r = get();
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
  put(r);
  return *r + mine * 0;  // <- here
}


int f40(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
{
  static int mine = 0;
  int *r = get();
  *r = 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = i;
    i++;
  }
  CERASTES_CHECK(*r == 1);  // <- here
  put(r);
  return mine * 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
