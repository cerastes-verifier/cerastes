// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): same-root occurrences are accepted anywhere: `requires(owns_range(p, n) && n > 1 && &p[1] != p)` (both operands one parameter with element offsets) and the VALUE `r == (p + 1 == p + i)` in an `ensures`; the caller of the second learns `r == 1` for `i == 1`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int differ(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && &p[1] != p)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 1);

bool eq_off(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == (p + 1 == p + i));

int use_differ(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  return differ(a, 3);
}

int use_eq_off(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  bool s = eq_off(a, 3, 1);
  return s ? 1 : 0;
}
