// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 8 and edg-backend report 5 (probes r11, o02): an absent offset is zero, so `p + 0`, `&p[0]` and `p` are the same atom and partner each other
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies once the lowering reads a zero offset as no offset. UNSURE: the encoder accepts the pair (same_range_offset: an absent offset is zero); whether the lowering does is the il-analyst's sub-step; if not, this file is the pin of the refusal and its row becomes a `rejected`
#include <cerastes.h>

int same(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 0, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == n)
{
  (void)p;
  return n;
}

int same_addr(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(&p[0], n))
    CERASTES_ENSURES(r, cerastes_owns_range(p + 0, n) && r == n)
{
  (void)p;
  return n;
}
