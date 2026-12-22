// expect: error uninitialized @ L21
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_cell_token_held.c
// Pins: 0065 item 19 "Amended by S11" (19a): as the twin but the cell `r` points to is never written: a loop invariant that reads `*r` is `uninitialized` at the clause, one error (the clause holds of any `int`, so only the definedness row can fail)
// After the first run (question 160): the clause was `*r == 0`, which also failed `invariant-entry` on the same line (two errors), then `*r == *r`, which reads `*r` twice and so has two definedness rows, each covering for the other; now one read, the expect line as after the first change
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
  int *r = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*r <= 2147483647)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  free(r);
  return 0;
}
