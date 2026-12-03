// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7: an ordering in an annotation is a statement ("both non-null, in one object, p before q"), not a check: it draws no row; so p <= q gives !(q < p) in a check (the swap of order_negation_wrong.c)
// Pre-registered from record 0065 item 7 (Part C), before any run: verifies
#include <cerastes.h>

void order_kept(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(!(q < p));
  (void)p;
  (void)q;
}
