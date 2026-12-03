// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2: p + i, i + p and p + n on a pointer parameter under owns_range(p, n): the null, liveness and bound rows pass, one past the end is formed and never read
// Pre-registered from record 0065 item 2, before any run: verifies
#include <cerastes.h>

int third(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[2])
{
  (void)n;
  return *(p + 2);
}

int commuted(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  return *(i + p);
}

int one_past(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[0])
{
  [[maybe_unused]] int *e = p + n;
  return p[0];
}
