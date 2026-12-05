// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/heap_array_walk_pointer.c
// Pins: 0065 item 19 and item 13 narrowed (the off-by-one twin of heap_array_walk_pointer.c): the loop runs one step too far (`i <= n`, the invariant widened to `i <= n + 1` so that it holds, the quantifier and the read dropped), so the last write is `*q = 0` with `q == p + n`, the cell one past the n-slot block: the place holds the slots `[0, n)` only, so the write has no permission: `permission` at the `*`, one error
// Pre-registered from record 0065 items 3 and 19, before any run, as tests/memory/negative/ptr_arith_deref_one_past_pointer.c (a plain `*q` on `p + n` is `permission`); UNSURE: (a) `out-of-bounds` instead of or beside `permission` (the heap index twin heap_array_index_n.c gave `out-of-bounds`, but that is the subscript form, this is a dereference), (b) a second error at the `q++` (the pointer `p + n + 1` is past one-past) or at the invariant if the failed write does not end the path, (c) whether the program VERIFIES: that would be a possible unsoundness
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int walk_zero(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int *q = p;
  int i = 0;
  CERASTES_INVARIANT(q == p + i && 0 <= i && i <= n + 1)
  CERASTES_DECREASES(n + 1 - i)
  for (; i <= n; i++, q++) {
    *q = 0;  // <- here
  }
  free(p);
  return 0;
}
