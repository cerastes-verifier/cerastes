// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0081 item 4 (order D), at an offset over structures: a function forwards the tail of its own range, `(&p[k], n - k)` with `k < n` (over structures `&p[n]` may point outside the structures held, a row older than order D): the callee's marked rows, shape row and liveness row hold and the range comes back
// Pre-registered from the M4.5e1f plan section 4 (Part D), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

void touch(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)p;
  (void)n;
}

void forward_tail(struct P *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= k && k < n && n < 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  touch(&p[k], n - k);
}
