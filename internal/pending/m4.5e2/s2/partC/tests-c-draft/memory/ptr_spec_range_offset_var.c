// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 8: the offset is a parameter `k` (held to the count's rule), spelled `&p[k]` and `p + k`; `0 <= k` is stated (the shape line's `0 <= k`); the caller lends [2, 4) of its [0, m)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies. UNSURE: whether the second call after a call that returned the sub-range at offset 2 sees it again (it is the call-return framing the spike S52 (a) checked once)
#include <cerastes.h>

int at_addr(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(&p[k], n) && 0 <= k && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(&p[k], n) && r == p[k])
{
  (void)n;
  return p[k];
}

int at_add(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n) && r == p[k])
{
  (void)n;
  return p[k];
}

int use(int *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && 4 <= m)
    CERASTES_ENSURES(cerastes_owns_range(q, m))
{
  (void)m;
  (void)at_addr(q, 2, 2);
  return at_add(q, 2, 2);
}
