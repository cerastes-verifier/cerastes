// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7: p + i and p + m in a loop invariant (q == p + i, with 0 <= i <= n first so the bound obligation of the position holds under the conjuncts before it; p <= p + m, which the requires' m <= n makes a well-formed address that the loop never changes) and p + n in an ensures (r == p + n), over a pointer local stepped with q++ (Part B)
// Pre-registered from record 0065 item 7 (Part C), before any run: verifies
#include <cerastes.h>

int *seek(int *p, int n, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && 0 <= m && m <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + n)
{
  int *q = p;
  int i = 0;
  (void)m;
  CERASTES_INVARIANT(0 <= i && i <= n && q == p + i && p <= p + m)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q++;
    i++;
  }
  return q;
}
