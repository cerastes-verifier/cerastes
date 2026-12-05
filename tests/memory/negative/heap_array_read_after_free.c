// expect: error lifetime @ L20
// mode: c23, c++20
// twin: tests/memory/heap_array_first_slot.c
// Pins: 0065 item 17, trap T1 (the read form): after `free(p)` of an n-slot block, the read `p[1]` through the freed pointer: `lifetime` at the read, one error (as ptr_arith_add_after_free.c; corrected once from `permission`: the indexed use of a freed pointer is a lifetime error)
// Pre-registered from record 0065 item 17 (T1), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r <= 2147483647)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 7;
  free(p);
  int v = p[1];  // <- here
  return v;
}
