// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_unrelated.c
// Pins: 0088 item 1e: two parameters may be members of one object, which C orders: the negation is no longer provable (the base reports it too: it cannot tell the two blocks apart or together)
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one check error
#include <cerastes.h>

void params(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q))
{
  CERASTES_CHECK(!(p < q));  // <- here
}
