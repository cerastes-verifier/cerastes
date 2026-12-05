// expect: error out-of-bounds @ L19
// mode: c23, c++20
// twin: tests/memory/heap_array_first_slot.c
// Pins: 0065 item 16 (the block's length is `n`): a store at index `n` of an n-slot block: the bound row fails at the store, `out-of-bounds`, one error (the first run showed no `permission` row beside it: corrected once)
// Pre-registered from record 0065 item 16, before any run; both errors at the marked line (out-of-bounds and permission), as for `owns_range` (tests/memory/negative/range_index_bound_high.c); UNSURE whether a heap block's bound row exists (a block's `len(block_of(p))` gives no `out-of-bounds` row if the subscript's bound is only the permission: then permission alone)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 7)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 7;
  p[n] = 8;  // <- here
  int v = p[0];
  free(p);
  return v;
}
