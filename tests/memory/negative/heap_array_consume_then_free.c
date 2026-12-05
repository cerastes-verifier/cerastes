// expect: error invalid-free @ L22
// mode: c23, c++20
// twin: tests/memory/heap_array_borrow.c
// Pins: 0065 items 17 ("A borrow of the block is no new rule"): a callee that CONSUMES the range (`requires cerastes_owns_range(q, n)` and no `ensures`) keeps the elements, the token stays with the caller, so the `free` that follows is `invalid-free` ("frees `p` without owning all of it"), one error at the `free` (the failed row ends the path: no leak)
// Pre-registered from record 0065 item 17 (the borrow line), before any run; UNSURE: (a) that the consume is accepted at the call (`q` keeps the `ref_to_uninit` marker: only its `requires` reads the range, there is no `ensures`; the borrow test fills the block and uses a plain parameter), (b) that no `leak` is reported beside the invalid-free
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void drop_range(int *q CERASTES_REF_TO_UNINIT, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 1 <= n);

int consume_then_free(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  drop_range(p, n);
  free(p);  // <- here
  return 0;
}
