// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 8: `reads_range(p + 1, n)` of a `const` pointee, the caller's `reads_range(q, m)` lends the one-element sub-range at offset 1 and its value is observed
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies
#include <cerastes.h>

int second(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && r == p[1])
{
  (void)n;
  return p[1];
}

int use(const int *q, int m)
    CERASTES_REQUIRES(cerastes_reads_range(q, m) && 2 <= m)
    CERASTES_ENSURES(r, cerastes_reads_range(q, m) && r == q[1])
{
  (void)m;
  return second(q, 1);
}
