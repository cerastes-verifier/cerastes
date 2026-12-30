// expect: error overflow @ L21
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_later_clause.c
// Pins: the read of `*r` from a held cell, with no token of its block, in the copy of the earlier invariants that a later clause's overflow check is made under (the token-free arm of the read chain): without it that copy reads 0, `*r == 1` is false in it, and the overflow is not reported. `g` puts the heap into the program, so the read has both arms
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the third invariant clause, the overflow one
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int *cell(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 1);

int f(int n)
    CERASTES_REQUIRES(50 <= n && n <= 100)
{
  int *r = cell();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*r == 1)
  CERASTES_DECREASES(n - i)
  CERASTES_INVARIANT(n + 2147483600 > 0)  // <- here
  while (i < n) {
    i++;
  }
  return r == NULL ? -1 : 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
