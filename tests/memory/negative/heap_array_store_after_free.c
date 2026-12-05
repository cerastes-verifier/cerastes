// expect: error lifetime @ L21
// mode: c23, c++20
// twin: tests/memory/heap_array_first_slot.c
// Pins: 0065 item 17, trap T1 (unsound if missed): after `free(p)` of an n-slot block, `p[1] = 0` must not verify: `free` consumes every slot's permission over `[0, len)` (the length-generic range rows), not slot 0 only: `lifetime` at the store, one error (corrected once from `permission`: the use of a freed pointer is a lifetime error, as ptr_arith_add_after_free.c)
// Pre-registered from record 0065 item 17 (T1), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 7)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 7;
  int v = p[0];
  free(p);
  p[1] = 0;  // <- here
  return v;
}
