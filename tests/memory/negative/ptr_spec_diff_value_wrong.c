// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_order.c
// Pins: 0065 item 7: the body returns p, the ensures says r - p == k: the postcondition fails at the return (k may be nonzero); p <= r holds
// Pre-registered from record 0065 item 7 (Part C), before any run: postcondition at the return
#include <cerastes.h>

int *advance(int *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= k && k <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r - p == k)
{
  (void)n;
  (void)k;
  return p;  // <- here
}
