// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 17 (the rows that state `len == 1` for an uncounted `owns_block`, here at a LOOP ENTRY): a loop invariant `cerastes_owns_block(p)` for a pointer that holds an n-slot block takes it as one object: `permission` ("this loop's invariant takes `p` as one object, but it may be an array") at the invariant's line, one error (the `n`-slot form of the loop is `cerastes_owns_range(p, n)` or a `cerastes_forall` invariant, as heap_array_fill_read.c)
// Pre-registered from record 0065 item 17, written after the first mutation run (the loop-entry `len == 1` row had no twin); probe build/m4.5e2/s5/tm4/probe/loopown.c: one error at the invariant's line in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int loop_owns_block(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns_block(p))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
  free(p);
  return 0;
}
