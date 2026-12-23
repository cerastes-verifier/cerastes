// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_cell_token_held.c
// Pins: 0065 item 19 "Amended by S11" (19a): as the twin but `r = p + n` is one past the end of the block: a loop invariant reads `*r`, which the loop does not hold (the bounds of the range arm of the read chain): `permission` at the clause, one error
// Pre-registered by S11 session 1's mutation triage (test-mutator-c), before any run of this file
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
  int *r = p + n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*r == 0)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  free(p);
  return r == NULL ? -1 : 0;
}
