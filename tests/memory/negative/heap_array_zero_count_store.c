// expect: error out-of-bounds @ L16
// mode: c23, c++20
// twin: tests/memory/heap_array_zero_count.c
// Pins: 0065 item 16 (a count of zero gives a block of length zero): the result may be a non-null block of length zero (C23 7.24.3), and `p[0] = 1` writes slot 0 of it: the bound row and the slot's permission each fail at the store, ONE error at the store: `out-of-bounds` (the first run showed no `permission` row beside it: corrected once)
// Pre-registered from record 0065 item 16, before any run; UNSURE whether a heap block's bound row exists (permission alone if not), as for heap_array_index_n.c; the null-dereference row is answered by the `p != NULL` test
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int empty_block(int n)
    CERASTES_REQUIRES(n == 0)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p != NULL) {
    p[0] = 1;  // <- here
  }
  free(p);
  return 0;
}
