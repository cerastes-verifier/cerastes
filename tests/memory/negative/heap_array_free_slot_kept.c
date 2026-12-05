// expect: error invalid-free @ L25
// expect: error invalid-free @ L25
// mode: c23, c++20
// twin: tests/memory/heap_array_borrow.c
// Pins: 0065 item 17, trap T1 (H1 audit note 5: the marked range rows of `free` had no C test): a callee WITH a body that requires `owns(*q)` of one slot and ensures only `live(q)` keeps the slot, so the `free` of the whole block that follows does not own slot `k`: two `invalid-free` errors at the `free`, one per row: the liveness row (`frees p while a pointer to it may still be in use elsewhere`) and the marked range row (`frees p without owning all of it`); the marked range row is the one this test is for
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe b9b_keep_slot_body.c (two `invalid-free` at the `free`); UNSURE: whether the C++ mode reports the same two (the probe ran as C; its C++ twin cxx_b2 shapes report), and heap_array_consume_then_free.c reports one `invalid-free` for a callee without a body (a different shape)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void keep(int *q CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_live(q))
{
}
int f(int n, int k)
    CERASTES_REQUIRES(2 <= n && n <= 100 && 0 <= k && k < n)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  keep(&p[k]);
  free(p);  // <- here
  return 0;
}
