// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/ptr_spec_order_statement.c
// Pins: 0065 item 7: !(p < q) does not give q <= p: when p and q are two live objects, neither ordering statement holds (p < q is false, and so is q <= p); the check fails. The swap of the positive: the requires has !(q < p), the check wants p <= q
// Pre-registered from record 0065 item 7 (Part C), before any run: check at the check
#include <cerastes.h>

void order_lost(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && !(q < p))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(p <= q);  // <- here
  (void)p;
  (void)q;
}
