// expect: error invariant-entry @ L21
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_cell_callee_read.c
// Pins: 0065 item 19 "Amended by S11" (19a): a later clause is read only under the clauses before it: the first clause is false at entry and the second reads `*r`, a cell a callee took before the loop, so the one error is `invariant-entry` of the first clause, not `permission` for the second; both clauses stand on one line, so that the second's framing row is one of the expected line's rows (the loop body is unreachable under the invariant)
// Pre-registered by S11 session 1's mutation triage (test-mutator-c), before any run of this file
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int *cell(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 0);
void take(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p));

int f(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
{
  int *r = cell();
  take(r);
  int i = 0;
  CERASTES_INVARIANT(1 <= i && i <= n) CERASTES_INVARIANT(*r == 0)  // <- here
  CERASTES_DECREASES(n - i)
  while (i > n) {
    i--;
  }
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
